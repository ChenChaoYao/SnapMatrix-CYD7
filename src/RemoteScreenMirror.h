#pragma once

#include <Arduino.h>
#include <HTTPClient.h>
#include <PNGdec.h>
#include <new>
#include "DisplayDriver.h"
#include "SubsetFonts.h"

class RemoteScreenMirror {
public:
  volatile bool active = false;
  volatile uint32_t last_decode_ms = 0;
  char last_touch_info[80] = "none";

  void begin(volatile bool* updating_flag) {
    updating_flag_ptr = updating_flag;
    _inst = this;
    if (!mutex) {
      mutex = xSemaphoreCreateMutex();
    }
    if (!fetch_task_handle) {
      xTaskCreatePinnedToCore(mirrorFetchTask, "mirror_fetch", 6144, this, 1,
                              &fetch_task_handle, 0);
    }
  }

  bool isActive() const { return active; }
  String getTargetIP() const { return target_ip; }

  void enter(LGFX& lcd, const String& ip) {
    if (mutex) xSemaphoreTake(mutex, portMAX_DELAY);
    target_ip = ip;
    if (pending_buf) {
      free(pending_buf);
      pending_buf = nullptr;
      pending_len = 0;
    }
    etag_reset_requested = true;
    if (mutex) xSemaphoreGive(mutex);

    if (!png) {
      void* mem = ps_malloc(sizeof(PNG));
      if (!mem) mem = malloc(sizeof(PNG));
      if (mem) {
        png = new (mem) PNG();
      }
    }
    if (!row_pool) {
      row_pool = (uint16_t*)malloc(2160 * sizeof(uint16_t));
      if (row_pool) {
        srcRow0 = row_pool;
        srcRow1 = row_pool + 480;
        midRow  = row_pool + 960;
        outRow  = row_pool + 1440;
      }
    }

    first_frame = true;
    touch_held = false;
    entered_ms = millis();
    active = true;

    lcd.startWrite();
    lcd.setSwapBytes(false);
    lcd.fillScreen(TFT_BLACK);
    drawReturnSidebar(lcd);
    lcd.setFont(&fonts::efontTW_24_b);
    lcd.setTextSize(1);
    lcd.setTextDatum(textdatum_t::middle_center);
    lcd.setTextColor(TFT_CYAN, TFT_BLACK);
    lcd.drawString("連線至 U1 螢幕 (" + ip + ")...", 400, 240);
    lcd.endWrite();
  }

  void exit(LGFX& lcd) {
    active = false;
    if (touch_held) {
      touch_held = false;
      sendTouch("up", last_u1_x, last_u1_y);
    }
    if (mutex) xSemaphoreTake(mutex, portMAX_DELAY);
    if (pending_buf) {
      free(pending_buf);
      pending_buf = nullptr;
      pending_len = 0;
    }
    etag_reset_requested = true;
    if (mutex) xSemaphoreGive(mutex);
    target_lcd = nullptr;
    if (png) {
      png->~PNG();
      free(png);
      png = nullptr;
    }
    if (row_pool) {
      free(row_pool);
      row_pool = nullptr;
      srcRow0 = srcRow1 = midRow = outRow = nullptr;
    }
  }

  // Returns false when user taps the left 40px return sidebar to exit mirror mode.
  bool loop(LGFX& lcd) {
    if (!active) return false;

    uint8_t* buf = nullptr;
    uint32_t len = 0;
    if (mutex) xSemaphoreTake(mutex, portMAX_DELAY);
    if (pending_buf) {
      buf = pending_buf;
      len = pending_len;
      pending_buf = nullptr;
      pending_len = 0;
    }
    if (mutex) xSemaphoreGive(mutex);

    if (buf) {
      decodeAndDraw(lcd, buf, len);
      free(buf);
    }

    uint16_t tx = 0, ty = 0;
    bool touched = lcd.getTouch(&tx, &ty);

    if (!touched) {
      if (touch_held) {
        touch_held = false;
        sendTouch("up", last_u1_x, last_u1_y);
      }
      return true;
    }

    if (!touch_held && tx < 40) {
      if (millis() - entered_ms >= 350) {
        exit(lcd);
        return false;
      }
      return true;
    }

    if (tx >= 40) {
      int u1_x = constrain(((int)tx - 40) * 2 / 3, 0, 479);
      int u1_y = constrain(((int)ty) * 2 / 3, 0, 319);

      if (!touch_held) {
        touch_held = true;
        last_u1_x = u1_x;
        last_u1_y = u1_y;
        last_move_ms = millis();
        sendTouch("down", u1_x, u1_y);
      } else if (millis() - last_move_ms >= 50 &&
                 (abs(u1_x - last_u1_x) >= 3 || abs(u1_y - last_u1_y) >= 3)) {
        last_u1_x = u1_x;
        last_u1_y = u1_y;
        last_move_ms = millis();
        sendTouch("move", u1_x, u1_y);
      }
    }

    return true;
  }

private:
  static RemoteScreenMirror* _inst;

  volatile bool* updating_flag_ptr = nullptr;
  SemaphoreHandle_t mutex = nullptr;
  TaskHandle_t fetch_task_handle = nullptr;

  String target_ip;
  uint8_t* pending_buf = nullptr;
  uint32_t pending_len = 0;
  volatile bool etag_reset_requested = false;

  bool first_frame = true;
  bool touch_held = false;
  int last_u1_x = 0;
  int last_u1_y = 0;
  unsigned long entered_ms = 0;
  unsigned long last_move_ms = 0;

  PNG* png = nullptr;
  LGFX* target_lcd = nullptr;

  uint16_t* row_pool = nullptr;
  uint16_t* srcRow0 = nullptr;
  uint16_t* srcRow1 = nullptr;
  uint16_t* midRow  = nullptr;
  uint16_t* outRow  = nullptr;

  static inline uint16_t avg565(uint16_t a, uint16_t b) {
    return (a & b) + (((a ^ b) & 0xF7DE) >> 1);
  }

  static inline void scaleRow2to3_bswap(const uint16_t* src, uint16_t* dst) {
    for (int i = 0, j = 0; i < 480; i += 2, j += 3) {
      uint16_t a = src[i];
      uint16_t b = src[i + 1];
      uint16_t m = avg565(a, b);
      dst[j]     = __builtin_bswap16(a);
      dst[j + 1] = __builtin_bswap16(m);
      dst[j + 2] = __builtin_bswap16(b);
    }
  }

  static int pngDrawCallback(PNGDRAW* pDraw) {
    RemoteScreenMirror* self = _inst;
    if (!self || !self->active || !self->target_lcd || !self->png ||
        !self->row_pool) {
      return 0;
    }
    if (pDraw->iWidth <= 0 || pDraw->iWidth > 480 || pDraw->y < 0 ||
        pDraw->y >= 320) {
      return 1;
    }

    if ((pDraw->y & 1) == 0) {
      self->png->getLineAsRGB565(pDraw, self->srcRow0, PNG_RGB565_LITTLE_ENDIAN,
                                  0xffffffff);
      scaleRow2to3_bswap(self->srcRow0, self->outRow);
      self->target_lcd->pushImage(40, (pDraw->y >> 1) * 3, 720, 1,
                                  self->outRow);
    } else {
      self->png->getLineAsRGB565(pDraw, self->srcRow1, PNG_RGB565_LITTLE_ENDIAN,
                                  0xffffffff);
      for (int i = 0; i < 480; ++i) {
        self->midRow[i] = avg565(self->srcRow0[i], self->srcRow1[i]);
      }
      scaleRow2to3_bswap(self->midRow, self->outRow);
      self->target_lcd->pushImage(40, (pDraw->y >> 1) * 3 + 1, 720, 1,
                                  self->outRow);
      scaleRow2to3_bswap(self->srcRow1, self->outRow);
      self->target_lcd->pushImage(40, (pDraw->y >> 1) * 3 + 2, 720, 1,
                                  self->outRow);
    }
    return 1;
  }

  void drawReturnSidebar(LGFX& lcd) {
    uint16_t bar_bg = lcd.color565(18, 24, 38);
    uint16_t divider = lcd.color565(45, 65, 95);
    uint16_t pill_bg = lcd.color565(28, 42, 66);
    uint16_t pill_border = lcd.color565(56, 189, 248);

    lcd.fillRect(0, 0, 40, 480, bar_bg);
    lcd.drawFastVLine(39, 0, 480, divider);
    lcd.fillRect(760, 0, 40, 480, TFT_BLACK);

    lcd.fillRoundRect(4, 170, 32, 140, 8, pill_bg);
    lcd.drawRoundRect(4, 170, 32, 140, 8, pill_border);

    lcd.setFont(&snap_efontTW_16);
    lcd.setTextSize(1);
    lcd.setTextDatum(textdatum_t::middle_center);
    lcd.setTextColor(TFT_CYAN, pill_bg);
    lcd.drawString("<<", 20, 200);
    lcd.setTextColor(TFT_WHITE, pill_bg);
    lcd.drawString("返", 20, 240);
    lcd.drawString("回", 20, 272);
  }

  void decodeAndDraw(LGFX& lcd, uint8_t* png_buf, uint32_t png_len) {
    if (!png || !row_pool) return;
    target_lcd = &lcd;
    int res = png->openRAM(png_buf, png_len, pngDrawCallback);
    if (res == PNG_SUCCESS) {
      lcd.startWrite();
      lcd.setSwapBytes(false);
      if (first_frame) {
        lcd.fillRect(40, 0, 720, 480, TFT_BLACK);
        drawReturnSidebar(lcd);
        first_frame = false;
      }
      uint32_t dt = millis();
      png->decode(NULL, 0);
      last_decode_ms = millis() - dt;
      lcd.endWrite();
      png->close();
    } else {
      Serial.printf("[Mirror] PNG decode failed: %d\n", res);
    }
    target_lcd = nullptr;
  }

  void sendTouch(const char* action, int x, int y) {
    if (target_ip.length() == 0) return;
    HTTPClient http;
    char url[160];
    snprintf(url, sizeof(url), "http://%s/screen/touch?a=%s&x=%d&y=%d",
             target_ip.c_str(), action, x, y);
    http.begin(url);
    http.setConnectTimeout(200);
    http.setTimeout(200);
    http.addHeader("Connection", "close");
    int code = http.sendRequest("POST");
    http.end();
    snprintf(last_touch_info, sizeof(last_touch_info), "%s (%d,%d) http=%d",
             action, x, y, code);
  }

  static void mirrorFetchTask(void* param) {
    RemoteScreenMirror* self = static_cast<RemoteScreenMirror*>(param);
    char etag[32] = {0};

    while (true) {
      bool updating =
          (self->updating_flag_ptr && *(self->updating_flag_ptr));
      if (!self->active || updating) {
        if (self->mutex) xSemaphoreTake(self->mutex, portMAX_DELAY);
        if (self->pending_buf) {
          free(self->pending_buf);
          self->pending_buf = nullptr;
          self->pending_len = 0;
        }
        self->etag_reset_requested = false;
        if (self->mutex) xSemaphoreGive(self->mutex);
        etag[0] = '\0';
        vTaskDelay(pdMS_TO_TICKS(100));
        continue;
      }

      String ip;
      bool has_pending = false;
      if (self->mutex) xSemaphoreTake(self->mutex, portMAX_DELAY);
      if (self->etag_reset_requested) {
        etag[0] = '\0';
        self->etag_reset_requested = false;
      }
      has_pending = (self->pending_buf != nullptr);
      ip = self->target_ip;
      if (self->mutex) xSemaphoreGive(self->mutex);

      if (has_pending || ip.length() == 0) {
        vTaskDelay(pdMS_TO_TICKS(10));
        continue;
      }

      HTTPClient http;
      String url = "http://" + ip + "/screen/snapshot";
      http.begin(url);
      http.setConnectTimeout(1000);
      http.setTimeout(1000);
      if (etag[0] != '\0') {
        http.addHeader("If-None-Match", etag);
      }
      const char* headerKeys[] = {"ETag"};
      http.collectHeaders(headerKeys, 1);

      int httpCode = http.GET();
      if (httpCode != 200) {
        http.end();
        vTaskDelay(pdMS_TO_TICKS(50));
        continue;
      }

      int len = http.getSize();
      if (len <= 0 || len > 512 * 1024) {
        http.end();
        vTaskDelay(pdMS_TO_TICKS(50));
        continue;
      }

      uint8_t* buf = (uint8_t*)ps_malloc(len);
      if (!buf) buf = (uint8_t*)malloc(len);
      if (!buf) {
        http.end();
        vTaskDelay(pdMS_TO_TICKS(50));
        continue;
      }

      String new_etag = http.header("ETag");
      WiFiClient* stream = http.getStreamPtr();
      size_t readBytes = stream->readBytes(buf, len);
      http.end();

      if (readBytes != (size_t)len) {
        etag[0] = '\0';
        free(buf);
        vTaskDelay(pdMS_TO_TICKS(50));
        continue;
      }

      if (new_etag.length() > 0) {
        strncpy(etag, new_etag.c_str(), sizeof(etag) - 1);
        etag[sizeof(etag) - 1] = '\0';
      }

      bool stored = false;
      if (self->mutex) xSemaphoreTake(self->mutex, portMAX_DELAY);
      if (self->active && self->pending_buf == nullptr) {
        self->pending_buf = buf;
        self->pending_len = (uint32_t)len;
        stored = true;
      }
      if (self->mutex) xSemaphoreGive(self->mutex);

      if (!stored) {
        free(buf);
      }
      vTaskDelay(pdMS_TO_TICKS(5));
    }
  }
};

RemoteScreenMirror* RemoteScreenMirror::_inst = nullptr;
