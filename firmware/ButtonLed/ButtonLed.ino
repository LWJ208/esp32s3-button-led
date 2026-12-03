// ESP32-S3 串口控制 LED + 按键计数器
// 结构：主循环里只做两件事——收串口、扫按键，两者都不阻塞。
// 未使用 delay()，所以按住按键期间串口照样能响应命令。
//
// 注意：本文件尚未在实物上编译烧录，请按 README 的步骤自己验证一遍再提交。

const uint8_t LED_PIN = 4;
const uint8_t BUTTON_PIN = 5;

const uint32_t DEBOUNCE_MS = 30;   // 稳定确认时间，实际值记进 test-record.md
const size_t MAX_LINE = 32;        // 单行最多 32 个命令字符

bool ledState = false;
uint32_t count = 0;

bool lastRaw = false;
bool stableState = false;
uint32_t lastChange = 0;

String line = "";
bool overflow = false;

void applyLed() {
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
}

void processLine() {
  if (overflow) {                      // 超长行：整行丢弃，只报一次
    overflow = false;
    line = "";
    Serial.println("ERR");
    return;
  }
  if (line.length() == 0) return;      // 空行忽略

  if (line == "ON") {
    ledState = true;
    applyLed();
    Serial.println("OK LED=1");
  } else if (line == "OFF") {
    ledState = false;
    applyLed();
    Serial.println("OK LED=0");
  } else if (line == "STATUS") {
    Serial.printf("LED=%d COUNT=%lu\n", ledState ? 1 : 0, (unsigned long)count);
  } else if (line == "RESET") {
    count = 0;
    Serial.println("OK COUNT=0");
  } else if (line == "HELP") {
    // 只提示用法，不改变 LED 与计数
    Serial.println("HELP: ON OFF STATUS RESET");
  } else {
    Serial.println("ERR");
  }
  line = "";
}

void handleSerial() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') { processLine(); continue; }
    if (overflow) continue;
    if (line.length() >= MAX_LINE) {   // 第 33 个字符起判超长
      overflow = true;
      line = "";
      continue;
    }
    line += c;
  }
}

void handleButton() {
  bool raw = (digitalRead(BUTTON_PIN) == LOW);   // 内部上拉，按下为低
  if (raw != lastRaw) {
    lastRaw = raw;
    lastChange = millis();
  }
  // 电平稳定超过 DEBOUNCE_MS 才认，只在下沿（按下）触发一次，松开不计数
  if ((millis() - lastChange) >= DEBOUNCE_MS && stableState != raw) {
    stableState = raw;
    if (stableState) {
      count++;
      ledState = !ledState;
      applyLed();
      Serial.printf("BUTTON COUNT=%lu LED=%d\n", (unsigned long)count, ledState ? 1 : 0);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  lastRaw = (digitalRead(BUTTON_PIN) == LOW);
  stableState = lastRaw;

  Serial.println("READY");
}

void loop() {
  handleSerial();
  handleButton();
}
