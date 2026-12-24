#include "src/core/statemachine/StateManager.h"
#include "src/core/display/WaveshareDisplay.h"

static display::WaveshareDisplay lcd;
static LGFX_Sprite sprite(&lcd);



void setup(void)
{
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {
    delay(10);
  }
  Serial.println("boot");

  statemachine::StateManager manager;
  manager.registerState();

  if (!lcd.begin()) {
    Serial.println("display init failed");
  }
  Serial.println("display ready");

  lcd.setBrightness(128);
  lcd.setColorDepth(16);
  lcd.fillScreen(TFT_NAVY);
  lcd.setTextColor(TFT_WHITE);
  lcd.setTextDatum(middle_center);
  lcd.setTextSize(3);
  lcd.drawString("hi rat", lcd.width() / 2, lcd.height() / 2);
  delay(2000);

  sprite.setColorDepth(4);
  sprite.createSprite(65, 65);
  sprite.fillRect(10, 10, 45, 45, 1);
  sprite.fillCircle(32, 32, 22, 2);
  sprite.fillTriangle(32, 12, 15, 43, 49, 43, 3);
  sprite.setPivot(32, 32);

  lcd.fillScreen(TFT_BLACK);
  lcd.startWrite();
}

void loop(void)
{
  static int count = 0;
  static int a = 0;
  static int x = 0;
  static int y = 0;
  static float zoom = 3;
  ++count;
  if ((a += 1) >= 360) a -= 360;
  if ((x += 2) >= lcd.width()) x -= lcd.width();
  if ((y += 1) >= lcd.height()) y -= lcd.height();
  sprite.setPaletteColor(1, lcd.color888( 0, 0, count & 0xFF));
  sprite.setPaletteColor(2, lcd.color888( 0,~count & 0xFF, 0));
  sprite.setPaletteColor(3, lcd.color888( count & 0xFF, 0, 0));

  sprite.pushRotateZoom(x, y, a, zoom, zoom, 0);

  if ((count % 500) == 0) {
    Serial.printf("loop %d\n", count);
  }
}
