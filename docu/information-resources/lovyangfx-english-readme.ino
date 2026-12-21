// English translation of LovyanGFX examples/HowToUse/1_simple_use/1_simple_use.ino
// Original (Japanese comments): https://github.com/lovyan03/LovyanGFX/tree/master/examples/HowToUse
// Only the comments were translated, the code is unchanged.
// NOTE: this is a reference file only, not part of the tamagotchi sketch.

// ※  If you use a supported board outside the Arduino IDE,
// or if the board is not in the Board Manager ( TTGO T-Wristband, ESP-WROVER-KIT etc. ),
// write the matching #define LGFX_～ BEFORE #include <LovyanGFX.hpp>.

// #define LGFX_M5STACK                       // M5Stack M5Stack Basic / Gray / Go / Fire
// #define LGFX_M5STACK_CORE2                 // M5Stack M5Stack Core2
// #define LGFX_M5STACK_COREINK               // M5Stack M5Stack CoreInk
// #define LGFX_M5STICK_C                     // M5Stack M5Stick C / CPlus
// #define LGFX_M5PAPER                       // M5Stack M5Paper
// #define LGFX_M5TOUGH                       // M5Stack M5Tough
// #define LGFX_M5ATOMS3                      // M5Stack M5ATOMS3
// #define LGFX_ODROID_GO                     // ODROID-GO
// #define LGFX_TTGO_TS                       // TTGO TS
// #define LGFX_TTGO_TWATCH                   // TTGO T-Watch
// #define LGFX_TTGO_TWRISTBAND               // TTGO T-Wristband
// #define LGFX_TTGO_TDISPLAY                 // TTGO T-Display
// #define LGFX_DDUINO32_XS                   // DSTIKE D-duino-32 XS
// #define LGFX_LOLIN_D32_PRO                 // LoLin D32 Pro
// #define LGFX_LOLIN_S3_PRO                  // LoLin S3 Pro
// #define LGFX_ESP_WROVER_KIT                // Espressif ESP-WROVER-KIT
// #define LGFX_ESP32_S3_BOX                  // Espressif ESP32-S3-BOX
// #define LGFX_ESP32_S3_BOX_LITE             // Espressif ESP32-S3-BOX Lite
// #define LGFX_WIFIBOY_PRO                   // WiFiBoy Pro
// #define LGFX_WIFIBOY_MINI                  // WiFiBoy mini
// #define LGFX_MAKERFABS_TOUCHCAMERA         // Makerfabs Touch with Camera
// #define LGFX_MAKERFABS_MAKEPYTHON          // Makerfabs MakePython
// #define LGFX_MAKERFABS_TFT_TOUCH_SPI       // Makerfabs TFT Touch SPI
// #define LGFX_MAKERFABS_TFT_TOUCH_PARALLEL16// Makerfabs TFT Touch Parallel 16
// #define LGFX_WT32_SC01                     // Seeed WT32-SC01
// #define LGFX_WIO_TERMINAL                  // Seeed Wio Terminal
// #define LGFX_PYBADGE                       // Adafruit PyBadge
// #define LGFX_FUNHOUSE                      // Adafruit FunHouse
// #define LGFX_FEATHER_ESP32_S2_TFT          // Adafruit Feather ESP32 S2 TFT
// #define LGFX_FEATHER_ESP32_S3_TFT          // Adafruit Feather ESP32 S3 TFT
// #define LGFX_ESPBOY                        // ESPboy
// #define LGFX_WYWY_ESP32S3_HMI_DEVKIT       // wywy ESP32S3 HMI DevKit
// #define LGFX_SUNTON_ESP32_2432S028         // Sunton ESP32 2432S028

  #define LGFX_AUTODETECT // Auto detection (D-duino-32 XS, WT32-SC01 and PyBadge are excluded, because their panel ID cannot be read)

// If you define several boards, or define LGFX_AUTODETECT, the board is detected automatically at runtime.


// Include the header.
#include <LovyanGFX.hpp>

#include <LGFX_AUTODETECT.hpp>  // Provides the class "LGFX"
// #include <lgfx_user/LGFX_ESP32_sample.hpp> // Or prepare your own LGFX class instead

static LGFX lcd;                 // Create an LGFX instance.
static LGFX_Sprite sprite(&lcd); // If you use sprites, create an LGFX_Sprite instance.

// If you currently use TFT_eSPI and want to change your source code as little as possible, you can use this header.
// #include <LGFX_TFT_eSPI.hpp>
// static TFT_eSPI lcd;               // TFT_eSPI is defined as an alias of LGFX.
// static TFT_eSprite sprite(&lcd);   // TFT_eSprite is defined as an alias of LGFX_Sprite.


// If your hardware setup is not one of the supported boards, see examples/HowToUse/2_user_setting.ino .
// More setting examples are in the src/lgfx_user folder.


void setup(void)
{
// First, call the init function.
  lcd.init();


// Set the rotation, one of 4 directions 0～3. (4～7 additionally flip the image upside down.)
  lcd.setRotation(1);


// Set the backlight brightness in the range 0～255.
  lcd.setBrightness(128);


// Set the color mode if needed. (Default is 16)
// 16 sends less data over SPI and is faster, but red and blue only have 5 bits of gradation.
// 24 sends more data over SPI, but the color gradation looks nicer.
//lcd.setColorDepth(16);  // Set to RGB565, 16 bit
  lcd.setColorDepth(24);  // Set to RGB888, 24 bit (the colors actually shown are RGB666 18 bit, because of the panel's limits)


// The basic drawing functions are the following:
/*
  fillScreen    (                color);  // Fill the whole screen
  drawPixel     ( x, y         , color);  // Point
  drawFastVLine ( x, y   , h   , color);  // Vertical line
  drawFastHLine ( x, y, w      , color);  // Horizontal line
  drawRect      ( x, y, w, h   , color);  // Rectangle outline
  fillRect      ( x, y, w, h   , color);  // Filled rectangle
  drawRoundRect ( x, y, w, h, r, color);  // Rounded rectangle outline
  fillRoundRect ( x, y, w, h, r, color);  // Filled rounded rectangle
  drawCircle    ( x, y      , r, color);  // Circle outline
  fillCircle    ( x, y      , r, color);  // Filled circle
  drawEllipse   ( x, y, rx, ry , color);  // Ellipse outline
  fillEllipse   ( x, y, rx, ry , color);  // Filled ellipse
  drawLine      ( x0, y0, x1, y1        , color); // Straight line between 2 points
  drawTriangle  ( x0, y0, x1, y1, x2, y2, color); // Triangle outline between 3 points
  fillTriangle  ( x0, y0, x1, y1, x2, y2, color); // Filled triangle between 3 points
  drawBezier    ( x0, y0, x1, y1, x2, y2, color); // Bezier curve through 3 points
  drawBezier    ( x0, y0, x1, y1, x2, y2, x3, y3, color); // Bezier curve through 4 points
  drawArc       ( x, y, r0, r1, angle0, angle1, color);   // Arc outline
  fillArc       ( x, y, r0, r1, angle0, angle1, color);   // Filled arc
*/


// For example, drawPixel takes 3 arguments: X coordinate, Y coordinate, color.
  lcd.drawPixel(0, 0, 0xFFFF); // Draw a white point at coordinate 0:0


// There are functions that create color codes, you can use them to choose a color.
// The arguments are red, green and blue, each from 0～255.
// To avoid losing color information, color888 is recommended.
  lcd.drawFastVLine(2, 0, 100, lcd.color888(255,   0,   0)); // Draw a red vertical line
  lcd.drawFastVLine(4, 0, 100, lcd.color565(  0, 255,   0)); // Draw a green vertical line
  lcd.drawFastVLine(6, 0, 100, lcd.color332(  0,   0, 255)); // Draw a blue vertical line


// Without the color code functions it works like this:
// RGB888 24 bit -> uint32_t type
// RGB565 16 bit -> uint16_t type, int32_t type
// RGB332  8 bit -> uint8_t type

// A uint32_t value is treated as RGB888, 24 bit.
// You can write it as 2 hex digits each for red, green, blue, in that order.
// Use a uint32_t variable, add a U at the end of the number, or cast it to uint32_t.
  uint32_t red = 0xFF0000;
  lcd.drawFastHLine(0, 2, 100, red);            // Draw a red horizontal line
  lcd.drawFastHLine(0, 4, 100, 0x00FF00U);      // Draw a green horizontal line
  lcd.drawFastHLine(0, 6, 100, (uint32_t)0xFF); // Draw a blue horizontal line


// uint16_t and int32_t values are treated as RGB565, 16 bit.
// A plain number with nothing special written is an int32_t, so it uses this format.
// (This is done for compatibility with AdafruitGFX and TFT_eSPI.)
  uint16_t green = 0x07E0;
  lcd.drawRect(10, 10, 50, 50, 0xF800);         // Draw a red rectangle outline
  lcd.drawRect(12, 12, 50, 50, green);          // Draw a green rectangle outline
  lcd.drawRect(14, 14, 50, 50, (uint16_t)0x1F); // Draw a blue rectangle outline


// int8_t and uint8_t values are treated as RGB332, 8 bit.
  uint8_t blue = 0x03;
  lcd.fillRect(20, 20, 20, 20, (uint8_t)0xE0);  // Draw a filled red rectangle
  lcd.fillRect(30, 30, 20, 20, (uint8_t)0x1C);  // Draw a filled green rectangle
  lcd.fillRect(40, 40, 20, 20, blue);           // Draw a filled blue rectangle


// The color argument of the drawing functions can be left out.
// If you leave it out, the color set with setColor, or the last used color, is used as the drawing color.
// If you draw many times with the same color, leaving it out is slightly faster.
  lcd.setColor(0xFF0000U);                        // Set the drawing color to red
  lcd.fillCircle ( 40, 80, 20    );               // Filled circle in red
  lcd.fillEllipse( 80, 40, 10, 20);               // Filled ellipse in red
  lcd.fillArc    ( 80, 80, 20, 10, 0, 90);        // Filled arc in red
  lcd.fillTriangle(80, 80, 60, 80, 80, 60);       // Filled triangle in red
  lcd.setColor(0x0000FFU);                        // Set the drawing color to blue
  lcd.drawCircle ( 40, 80, 20    );               // Circle outline in blue
  lcd.drawEllipse( 80, 40, 10, 20);               // Ellipse outline in blue
  lcd.drawArc    ( 80, 80, 20, 10, 0, 90);        // Arc outline in blue
  lcd.drawTriangle(60, 80, 80, 80, 80, 60);       // Triangle outline in blue
  lcd.setColor(0x00FF00U);                        // Set the drawing color to green
  lcd.drawBezier( 60, 80, 80, 80, 80, 60);        // Quadratic bezier curve in green
  lcd.drawBezier( 60, 80, 80, 20, 20, 80, 80, 60);// Cubic bezier curve in green

// drawGradientLine draws a gradient line, here the colors can NOT be left out.
  lcd.drawGradientLine( 0, 80, 80, 0, 0xFF0000U, 0x0000FFU);// Gradient line from red to blue

  delay(1000);

// clear or fillScreen fill the whole screen.
// fillScreen is the same as fillRect over the whole screen, its color counts as the drawing color.
  lcd.fillScreen(0xFFFFFFu);  // Fill with white
  lcd.setColor(0x00FF00u);    // Set the drawing color to green
  lcd.fillScreen();           // Fill with green

// clear is separate from the drawing functions, it keeps its own color called the background color.
// The background color is rarely needed, but it is also used to fill the gap when scrolling.
  lcd.clear(0xFFFFFFu);       // Set the background color to white and fill
  lcd.setBaseColor(0x000000u);// Set the background color to black
  lcd.clear();                // Fill with black


// The SPI bus is taken and released automatically every time a drawing function is called,
// but if drawing speed matters, use startWrite and endWrite before and after drawing.
// Then the SPI bus is not taken and released every time, which makes it faster.
// For electronic paper (EPD), drawings after startWrite() only show up on screen when endWrite() is called.
  lcd.drawLine(0, 1, 39, 40, red);       // Take SPI bus, draw line, release SPI bus
  lcd.drawLine(1, 0, 40, 39, blue);      // Take SPI bus, draw line, release SPI bus
  lcd.startWrite();                      // Take SPI bus
  lcd.drawLine(38, 0, 0, 38, 0xFFFF00U); // Draw line
  lcd.drawLine(39, 1, 1, 39, 0xFF00FFU); // Draw line
  lcd.drawLine(40, 2, 2, 40, 0x00FFFFU); // Draw line
  lcd.endWrite();                        // Release SPI bus


// startWrite and endWrite count how often they were called internally,
// so when called repeatedly, only the first and the last call actually do something.
// Always use startWrite and endWrite in pairs.
// (If it is OK for you to keep the SPI bus to yourself, you can also call startWrite once at the start and never call endWrite.)
  lcd.startWrite();     // Count +1, take SPI bus
  lcd.startWrite();     // Count +1
  lcd.startWrite();     // Count +1
  lcd.endWrite();       // Count -1
  lcd.endWrite();       // Count -1
  lcd.endWrite();       // Count -1, release SPI bus
  lcd.endWrite();       // Does nothing
// If you call endWrite too often, nothing happens, and the count never goes below zero.


// If you want to force releasing / taking the SPI bus no matter what the startWrite count is,
// use endTransaction / beginTransaction.
// The count is NOT reset, so be careful that it stays consistent.
  lcd.startWrite();       // Count +1, take SPI bus
  lcd.startWrite();       // Count +1
  lcd.drawPixel(0, 0);    // Draw
  lcd.endTransaction();   // Release SPI bus
  // Other SPI devices can be used here.
  // When using another device on the same SPI bus (like an SD card),
  // always make sure the SPI bus is released first.
  lcd.beginTransaction(); // Take SPI bus
  lcd.drawPixel(0, 0);    // Draw
  lcd.endWrite();         // Count -1
  lcd.endWrite();         // Count -1, release SPI bus



// Besides drawPixel, there is another function to draw a point called writePixel.
// drawPixel takes the SPI bus when needed,
// writePixel does not check the SPI bus state at all.
  lcd.startWrite();  // Take SPI bus
  for (uint32_t x = 0; x < 128; ++x) {
    for (uint32_t y = 0; y < 128; ++y) {
      lcd.writePixel(x, y, lcd.color888( x*2, x + y, y*2));
    }
  }
  lcd.endWrite();    // Release SPI bus
// For all functions whose name starts with write～, you must call startWrite yourself first.
// This applies to writePixel, writeFastVLine, writeFastHLine and writeFillRect.

  delay(1000);

// The same drawing functions can also draw into a sprite (off-screen).
// First set the sprite's color depth with setColorDepth. (If left out, 16 is used.)
//sprite.setColorDepth(1);   // Set to 1 bit ( 2 colors) palette mode
//sprite.setColorDepth(2);   // Set to 2 bit ( 4 colors) palette mode
//sprite.setColorDepth(4);   // Set to 4 bit (16 colors) palette mode
//sprite.setColorDepth(8);   // Set to RGB332, 8 bit
//sprite.setColorDepth(16);  // Set to RGB565, 16 bit
  sprite.setColorDepth(24);  // Set to RGB888, 24 bit


// ※ Calling createPalette() after setColorDepth(8); switches to 256 color palette mode
// sprite.createPalette();


// createSprite allocates the memory, with the width and height you give it.
// Memory use grows with color depth and area. If it is too big, the allocation fails, so be careful.
  sprite.createSprite(65, 65); // Create a sprite 65 wide and 65 high.

  for (uint32_t x = 0; x < 64; ++x) {
    for (uint32_t y = 0; y < 64; ++y) {
      sprite.drawPixel(x, y, lcd.color888(3 + x*4, (x + y)*2, 3 + y*4));  // Draw into the sprite
    }
  }
  sprite.drawRect(0, 0, 65, 65, 0xFFFF);

// pushSprite outputs the finished sprite at any coordinate.
// It is output to the LGFX that was passed as argument when the instance was created.
  sprite.pushSprite(64, 0);        // Draw the sprite at coordinate 64,0 on lcd

// If no target was passed when the sprite instance was created, or if you have several LGFX,
// you can also give the target as the first argument of pushSprite.
  sprite.pushSprite(&lcd, 0, 64);  // Draw the sprite at coordinate 0,64 on lcd

  delay(1000);

  // pushRotateZoom draws the sprite rotated and scaled.
  // The coordinate set with setPivot is the rotation center, and it is placed at the target coordinate.
  sprite.setPivot(32, 32);    // Use coordinate 32,32 as the center
  int32_t center_x = lcd.width()/2;
  int32_t center_y = lcd.height()/2;
  lcd.startWrite();
  for (int angle = 0; angle <= 360; ++angle) {
    sprite.pushRotateZoom(center_x, center_y, angle, 2.5, 3); // Draw at screen center, rotated by angle, 2.5x width, 3x height

    if ((angle % 36) == 0) lcd.display(); // For electronic paper: refresh the display once every 36 times
  }
  lcd.endWrite();

  delay(1000);

  // To free the memory of a sprite you no longer need, use deleteSprite.
  sprite.deleteSprite();

  // After deleteSprite, the same instance can be reused.
  sprite.setColorDepth(4);     // Set to 4 bit (16 colors) palette mode
  sprite.createSprite(65, 65);

  // In a palette mode sprite, the color argument of drawing functions is the palette number.
  // The real color is looked up in the palette when drawing with pushSprite etc.

  // In 4 bit (16 colors) palette mode, palette numbers 0～15 can be used.
  // The default palette goes from black (0) to white (last number), as a gradient.
  // To set a palette color, use setPaletteColor.
  sprite.setPaletteColor(1, 0x0000FFU);    // Set palette number 1 to blue
  sprite.setPaletteColor(2, 0x00FF00U);    // Set palette number 2 to green
  sprite.setPaletteColor(3, 0xFF0000U);    // Set palette number 3 to red

  sprite.fillRect(10, 10, 45, 45, 1);             // Filled rectangle with palette number 1
  sprite.fillCircle(32, 32, 22, 2);               // Filled circle with palette number 2
  sprite.fillTriangle(32, 12, 15, 43, 49, 43, 3); // Filled triangle with palette number 3

  // The last argument of pushSprite sets a color that is NOT drawn (transparent).
  sprite.pushSprite( 0,  0, 0);  // Draw the sprite with palette 0 as transparent
  sprite.pushSprite(65,  0, 1);  // Draw the sprite with palette 1 as transparent
  sprite.pushSprite( 0, 65, 2);  // Draw the sprite with palette 2 as transparent
  sprite.pushSprite(65, 65, 3);  // Draw the sprite with palette 3 as transparent

  delay(5000);

  lcd.startWrite(); // Calling startWrite() here keeps the SPI bus taken (never released).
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

  if ((count % 100) == 0) lcd.display(); // For electronic paper: refresh the display once every 100 times
}
