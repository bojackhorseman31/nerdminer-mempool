#include "displayDriver.h"

#ifdef T_DISPLAY

#include <TFT_eSPI.h>
#include "media/images_320_170.h"
#include "media/myFonts.h"
#include "media/Free_Fonts.h"
#include "version.h"
#include "monitor.h"
#include "OpenFontRender.h"
#include "rotation.h"

#define WIDTH 340
#define HEIGHT 170

OpenFontRender render;
TFT_eSPI tft = TFT_eSPI();                  // Invoke library, pins defined in User_Setup.h
TFT_eSprite background = TFT_eSprite(&tft); // Invoke library sprite

void tDisplay_Init(void)
{
      //Init pin 15 to eneble 5V external power (LilyGo bug)
#ifdef PIN_ENABLE5V
    pinMode(PIN_ENABLE5V, OUTPUT);
    digitalWrite(PIN_ENABLE5V, HIGH);
#endif
  
  tft.init();
  #ifdef LILYGO_S3_T_EMBED
  tft.setRotation(ROTATION_270);
  #else
  tft.setRotation(ROTATION_90);
  #endif
  tft.setSwapBytes(true);                 // Swap the colour byte order when rendering
  background.createSprite(WIDTH, HEIGHT); // Background Sprite
  background.setSwapBytes(true);
  render.setDrawer(background);  // Link drawing object to background instance (so font will be rendered on background)
  render.setLineSpaceRatio(0.9); // Espaciado entre texto

  // Load the font and check it can be read OK
  // if (render.loadFont(NotoSans_Bold, sizeof(NotoSans_Bold))) {
  if (render.loadFont(DigitalNumbers, sizeof(DigitalNumbers)))
  {
    Serial.println("Initialise error");
    return;
  }
}

void tDisplay_AlternateScreenState(void)
{
  int screen_state = digitalRead(TFT_BL);
  Serial.println("Switching display state");
  digitalWrite(TFT_BL, !screen_state);
}

void tDisplay_AlternateRotation(void)
{
  tft.setRotation( flipRotation(tft.getRotation()) );
}

void tDisplay_MinerScreen(unsigned long mElapsed)
{
  mining_data data = getMiningData(mElapsed);

  // Print background screen
  background.pushImage(0, 0, MinerWidth, MinerHeight, MinerScreen);

  Serial.printf(">>> Completed %s share(s), %s Khashes, avg. hashrate %s KH/s\n",
                data.completedShares.c_str(), data.totalKHashes.c_str(), data.currentHashRate.c_str());

  // Hashrate
  render.setFontSize(35);
  render.setCursor(19, 118);
  render.setFontColor(TFT_BLACK);

  render.rdrawString(data.currentHashRate.c_str(), 118, 114, TFT_BLACK);
  // Total hashes
  render.setFontSize(18);
  render.rdrawString(data.totalMHashes.c_str(), 268, 138, TFT_BLACK);
  // Block templates
  render.setFontSize(18);
  render.drawString(data.templates.c_str(), 186, 20, 0xDEDB);
  // Best diff
  render.drawString(data.bestDiff.c_str(), 186, 48, 0xDEDB);
  // 32Bit shares
  render.setFontSize(18);
  render.drawString(data.completedShares.c_str(), 186, 76, 0xDEDB);
  // Hores
  render.setFontSize(14);
  render.rdrawString(data.timeMining.c_str(), 315, 104, 0xDEDB);

  // Valid Blocks
  render.setFontSize(24);
  render.drawString(data.valids.c_str(), 285, 56, 0xDEDB);

  // Print Temp
  render.setFontSize(10);
  render.rdrawString(data.temp.c_str(), 239, 1, TFT_BLACK);

  render.setFontSize(4);
  render.rdrawString(String(0).c_str(), 244, 3, TFT_BLACK);

  // Print Hour
  render.setFontSize(10);
  render.rdrawString(data.currentTime.c_str(), 286, 1, TFT_BLACK);

  // Push prepared background to screen
  background.pushSprite(0, 0);
}

void tDisplay_ClockScreen(unsigned long mElapsed)
{
  clock_data data = getClockData(mElapsed);

  // Print background screen
  background.pushImage(0, 0, minerClockWidth, minerClockHeight, minerClockScreen);

  Serial.printf(">>> Completed %s share(s), %s Khashes, avg. hashrate %s KH/s\n",
                data.completedShares.c_str(), data.totalKHashes.c_str(), data.currentHashRate.c_str());

  // Hashrate
  render.setFontSize(25);
  render.setCursor(19, 122);
  render.setFontColor(TFT_BLACK);
  render.rdrawString(data.currentHashRate.c_str(), 94, 129, TFT_BLACK);

  // Print BTC Price
  background.setFreeFont(FSSB9);
  background.setTextSize(1);
  background.setTextDatum(TL_DATUM);
  background.setTextColor(TFT_BLACK);
  background.drawString(data.btcPrice.c_str(), 202, 3, GFXFF);

  // Print BlockHeight
  render.setFontSize(18);
  render.rdrawString(data.blockHeight.c_str(), 254, 140, TFT_BLACK);

  // Print Hour
  background.setFreeFont(FF23);
  background.setTextSize(2);
  background.setTextColor(0xDEDB, TFT_BLACK);

  background.drawString(data.currentTime.c_str(), 130, 50, GFXFF);

  // Push prepared background to screen
  background.pushSprite(0, 0);
}

void tDisplay_GlobalHashScreen(unsigned long mElapsed)
{
  coin_data data = getCoinData(mElapsed);

  // Print background screen
  background.pushImage(0, 0, globalHashWidth, globalHashHeight, globalHashScreen);

  Serial.printf(">>> Completed %s share(s), %s Khashes, avg. hashrate %s KH/s\n",
                data.completedShares.c_str(), data.totalKHashes.c_str(), data.currentHashRate.c_str());

  // Print BTC Price
  background.setFreeFont(FSSB9);
  background.setTextSize(1);
  background.setTextDatum(TL_DATUM);
  background.setTextColor(TFT_BLACK);
  background.drawString(data.btcPrice.c_str(), 198, 3, GFXFF);

  // Print Hour
  background.setFreeFont(FSSB9);
  background.setTextSize(1);
  background.setTextDatum(TL_DATUM);
  background.setTextColor(TFT_BLACK);
  background.drawString(data.currentTime.c_str(), 268, 3, GFXFF);

  // Print Last Pool Block
  background.setFreeFont(FSS9);
  background.setTextDatum(TR_DATUM);
  background.setTextColor(0x9C92);
  background.drawString(data.halfHourFee.c_str(), 302, 52, GFXFF);

  // Print Difficulty
  background.setFreeFont(FSS9);
  background.setTextDatum(TR_DATUM);
  background.setTextColor(0x9C92);
  background.drawString(data.netwrokDifficulty.c_str(), 302, 88, GFXFF);

  // Print Global Hashrate
  render.setFontSize(17);
  render.rdrawString(data.globalHashRate.c_str(), 274, 145, TFT_BLACK);

  // Print BlockHeight
  render.setFontSize(28);
  render.rdrawString(data.blockHeight.c_str(), 140, 104, 0xDEDB);

  // Draw percentage rectangle
  int x2 = 2 + (138 * data.progressPercent / 100);
  background.fillRect(2, 149, x2, 168, 0xDEDB);

  // Print Remaining BLocks
  background.setTextFont(FONT2);
  background.setTextSize(1);
  background.setTextDatum(MC_DATUM);
  background.setTextColor(TFT_BLACK);
  background.drawString(data.remainingBlocks.c_str(), 72, 159, FONT2);

  // Push prepared background to screen
  background.pushSprite(0, 0);
}


void tDisplay_BTCprice(unsigned long mElapsed)
{
  clock_data data = getClockData(mElapsed);
  data.currentDate ="01/12/2023";
  
  //if(data.currentDate.indexOf("12/2023")>) { tDisplay_ChristmasContent(data); return; }

  // Print background screen
  background.pushImage(0, 0, priceScreenWidth, priceScreenHeight, priceScreen);

  Serial.printf(">>> Completed %s share(s), %s Khashes, avg. hashrate %s KH/s\n",
                data.completedShares.c_str(), data.totalKHashes.c_str(), data.currentHashRate.c_str());

  // Hashrate
  render.setFontSize(25);
  render.setCursor(19, 122);
  render.setFontColor(TFT_BLACK);
  render.rdrawString(data.currentHashRate.c_str(), 94, 129, TFT_BLACK);

  // Print BlockHeight
  render.setFontSize(18);
  render.rdrawString(data.blockHeight.c_str(), 254, 138, TFT_WHITE);

  // Print Hour
  
  background.setFreeFont(FSSB9);
  background.setTextSize(1);
  background.setTextDatum(TL_DATUM);
  background.setTextColor(TFT_BLACK);
  background.drawString(data.currentTime.c_str(), 222, 3, GFXFF);

  // Print BTC Price 
  background.setFreeFont(FF24);
  background.setTextDatum(TR_DATUM);
  background.setTextSize(1);
  background.setTextColor(0xDEDB, TFT_BLACK);
  background.drawString(data.btcPrice.c_str(), 300, 58, GFXFF);

  // Push prepared background to screen
  background.pushSprite(0, 0);
}

// ---------------------------------------------------------------------------
// Custom screen: "Mi minero" (drawn in code, no background image)
// ---------------------------------------------------------------------------
#define MY_ORANGE 0xFC60   // bitcoin orange
#define MY_GREY   0x9CF3
#define MY_PANEL  0x18E3

void tDisplay_MyScreen(unsigned long mElapsed)
{
  my_data data = getMyData(mElapsed);

  background.fillSprite(TFT_BLACK);

  // Header bar
  background.fillRect(0, 0, 320, 24, MY_ORANGE);
  background.setFreeFont(FSSB9);
  background.setTextSize(1);
  background.setTextColor(TFT_BLACK);
  background.setTextDatum(ML_DATUM);
  background.drawString("MI NERDMINER", 8, 12, GFXFF);
  background.setTextDatum(MR_DATUM);
  background.drawString(data.currentTime.c_str(), 312, 12, GFXFF);

  // BTC price (big)
  background.setFreeFont(FSSB18);
  background.setTextColor(TFT_WHITE);
  background.setTextDatum(ML_DATUM);
  background.drawString(data.btcPrice.c_str(), 8, 50, GFXFF);

  // Hashrate (right side)
  render.setFontSize(30);
  render.rdrawString(data.currentHashRate.c_str(), 270, 36, MY_ORANGE);
  background.setFreeFont(FSS9);
  background.setTextColor(MY_GREY);
  background.setTextDatum(ML_DATUM);
  background.drawString("KH/s", 276, 52, GFXFF);

  // Stats panel
  background.fillRoundRect(4, 78, 312, 88, 6, MY_PANEL);

  const int labelX = 14;
  const int valueX = 306;
  const int rows[3] = {96, 122, 148};
  const char *labels[3] = {"Mejor share hoy", "Record historico", "Distancia al bloque"};
  String values[3] = {data.bestToday, data.bestAll, data.distance};

  for (int i = 0; i < 3; i++) {
    background.setFreeFont(FSS9);
    background.setTextColor(MY_GREY);
    background.setTextDatum(ML_DATUM);
    background.drawString(labels[i], labelX, rows[i], GFXFF);

    background.setFreeFont(FSSB12);
    background.setTextColor(i == 2 ? MY_ORANGE : TFT_WHITE);
    background.setTextDatum(MR_DATUM);
    background.drawString(values[i].c_str(), valueX, rows[i], GFXFF);
  }

  Serial.printf(">>> [MyScreen] %s KH/s | hoy %s | record %s | distancia %s | uptime %s\n",
                data.currentHashRate.c_str(), data.bestToday.c_str(), data.bestAll.c_str(),
                data.distance.c_str(), data.timeMining.c_str());

  background.pushSprite(0, 0);
}

// ---------------------------------------------------------------------------
// Custom screen: "Mempool" (mempool.space style)
// ---------------------------------------------------------------------------
#define MP_BG      0x1083   // #11131f
#define MP_TEXT    TFT_WHITE
#define MP_DIM     0x8C71   // grey
#define MP_BLUE    0x4C1F   // block height label
#define MP_FEEBOX  0x2126

static uint16_t rgb565(uint32_t rgb) {
  return ((rgb >> 8) & 0xF800) | ((rgb >> 5) & 0x07E0) | ((rgb >> 3) & 0x001F);
}

// mempool.space fee colour scale (green = cheap -> purple = expensive)
static uint16_t feeColor(float fee) {
  static const float levels[] = {1,2,3,4,5,6,8,10,12,15,20,30,40,50,60,70,80,90,100,125,150,175,200,250,300,350,400,500,600,700,800,900,1000,1200,1400,1600,1800,2000};
  static const uint32_t colors[] = {0x557d00,0x5d7d01,0x637d02,0x6d7d04,0x757d05,0x7d7d06,0x867d08,0x8c7d09,0x957d0b,0x9b7d0c,0xa67d0e,0xaa7d0f,0xb27d10,0xbb7d11,0xbf7d12,0xbf7815,0xbf7319,0xbe6c1e,0xbe6820,0xbd6125,0xbd5c28,0xbc552d,0xbc4f30,0xbc4a34,0xbb4339,0xbb3d3c,0xbb373f,0xba3243,0xb92b48,0xb9254b,0xb8214d,0xb71d4f,0xb61951,0xb41453,0xb30e55,0xb10857,0xb00259,0xae005b};
  int i = 0;
  while (i < (int)(sizeof(levels) / sizeof(levels[0])) - 1 && fee >= levels[i + 1]) i++;
  return rgb565(colors[i]);
}

static String fmtFee(float fee) {
  if (fee <= 0) return "-";
  if (fee < 10) return String(fee, 1);
  return String((int)(fee + 0.5f));
}

static String fmtMinutes(long mins) {
  if (mins < 60) return String(mins) + "m";
  return String(mins / 60) + "h" + (mins % 60 < 10 ? "0" : "") + String(mins % 60);
}

// One "cube" like mempool.space: front face + top + right side for 3D look
static void drawBlock(int x, int y, int w, int h, uint16_t front, uint16_t top, uint16_t side,
                      const String &fee, const String &range, const String &txs, const String &when)
{
  const int d = 5; // depth
  background.fillTriangle(x, y, x + d, y - d, x + w + d, y - d, top);
  background.fillTriangle(x, y, x + w, y, x + w + d, y - d, top);
  background.fillTriangle(x + w, y, x + w + d, y - d, x + w + d, y + h - d, side);
  background.fillTriangle(x + w, y, x + w, y + h, x + w + d, y + h - d, side);
  background.fillRect(x, y, w, h, front);

  int cx = x + w / 2;
  background.setTextColor(MP_TEXT);
  background.setTextDatum(TC_DATUM);
  background.setFreeFont(FSSB9);
  background.drawString(("~" + fee).c_str(), cx, y + 3, GFXFF);
  background.setTextFont(1);
  background.drawString("sat/vB", cx, y + 21, 1);
  background.setTextColor(0xE71C);
  background.drawString(range.c_str(), cx, y + 31, 1);
  background.drawString(txs.c_str(), cx, y + 41, 1);
  background.setTextColor(MP_TEXT);
  background.drawString(when.c_str(), cx, y + 53, 1);
}

#define MP_ACCENT  0x9C7F   // light purple (like mined blocks) for "your" values
#define MP_ROW     0x18C6   // slightly lighter row stripe

// Same header on the Mempool and "Tu vs la red" screens: BTC price left, time right
static void drawMempoolHeader(const String &price, const String &time)
{
  background.setFreeFont(FSSB9);
  background.setTextColor(MP_TEXT);
  background.setTextDatum(TL_DATUM);
  background.drawString(price.c_str(), 6, 2, GFXFF);
  background.setTextDatum(TR_DATUM);
  background.drawString(time.c_str(), 314, 2, GFXFF);
}

void tDisplay_MempoolScreen(unsigned long mElapsed)
{
  mempool_data data = getMempoolData(mElapsed);

  background.fillSprite(MP_BG);

  drawMempoolHeader(data.btcPrice, data.currentTime);

  const int bw = 46, bh = 64, by = 40, gap = 6;
  const int sepX = 160;

  // Pending blocks: next block closest to the separator
  for (int i = 0; i < data.nPending; i++) {
    pending_block &b = data.pending[i];
    int x = sepX - 4 - bw - 5 - i * (bw + gap);
    uint16_t c = feeColor(b.medianFee);
    String range = fmtFee(b.feeLow) + "-" + fmtFee(b.feeHigh);
    String txs = String(b.nTx) + " tx";
    String when;
    if (i == MEMPOOL_BLOCKS_SHOWN - 1 && data.totalPendingBlocks > MEMPOOL_BLOCKS_SHOWN)
      when = "+" + String(data.totalPendingBlocks - i - 1) + " blq";
    else
      when = "en ~" + fmtMinutes((i + 1) * 10);
    drawBlock(x, by, bw, bh, c, background.alphaBlend(70, TFT_WHITE, c), background.alphaBlend(90, TFT_BLACK, c),
              fmtFee(b.medianFee), range, txs, when);
  }

  // Separator (dashed)
  for (int y = 28; y < by + bh + 4; y += 6)
    background.drawFastVLine(sepX, y, 3, MP_DIM);

  // Mined blocks: latest closest to the separator, height on top
  for (int i = 0; i < data.nMined; i++) {
    mined_block &b = data.mined[i];
    int x = sepX + 4 + i * (bw + gap);
    background.setTextFont(1);
    background.setTextColor(MP_BLUE);
    background.setTextDatum(TC_DATUM);
    background.drawString(String(b.height).c_str(), x + bw / 2 + 2, 26, 1);

    String when = "--";
    if (data.nowUtc && b.timestamp && data.nowUtc >= b.timestamp)
      when = "hace " + fmtMinutes((data.nowUtc - b.timestamp) / 60);
    uint16_t c = rgb565(0x4a3d8f), top = rgb565(0x6a5fb5), side = rgb565(0x2f2766);
    drawBlock(x, by, bw, bh, c, top, side, fmtFee(b.medianFee), "", String(b.txCount) + " tx", when);
  }

  // Bottom: network vs me
  const char *titles[2] = {"HASHRATE", "DIFICULTAD"};
  const char *k1[2] = {"Red", "Red"};
  const char *k2[2] = {"Tu", "Tu mejor"};
  String v1[2] = {data.netHashrate, data.netDifficulty};
  String v2[2] = {data.myHashrate, data.bestShare};
  const int py = 114, pw = 154, ph = 52;
  for (int i = 0; i < 2; i++) {
    int x = 4 + i * (pw + 4);
    background.fillRoundRect(x, py, pw, ph, 5, MP_FEEBOX);
    background.setTextFont(1);
    background.setTextColor(MP_DIM);
    background.setTextDatum(TL_DATUM);
    background.drawString(titles[i], x + 7, py + 5, 1);
    background.setTextFont(2);
    background.setTextColor(MP_DIM);
    background.drawString(k1[i], x + 7, py + 15, 2);
    background.drawString(k2[i], x + 7, py + 32, 2);
    background.setTextDatum(TR_DATUM);
    background.setTextColor(MP_TEXT);
    background.drawString(v1[i].c_str(), x + pw - 7, py + 15, 2);
    background.setTextColor(MP_ACCENT);
    background.drawString(v2[i].c_str(), x + pw - 7, py + 32, 2);
  }

  if (data.nPending == 0 && data.nMined == 0) {
    background.setFreeFont(FSS9);
    background.setTextColor(MP_DIM);
    background.setTextDatum(MC_DATUM);
    background.drawString("Cargando mempool...", 160, 72, GFXFF);
  }

  background.pushSprite(0, 0);
}

// ---------------------------------------------------------------------------
// Custom screen: "Tu vs la red"
// ---------------------------------------------------------------------------
void tDisplay_VsNetScreen(unsigned long mElapsed)
{
  vsnet_data data = getVsNetData(mElapsed);

  background.fillSprite(MP_BG);
  drawMempoolHeader(data.btcPrice, data.currentTime);

  const char *labels[] = {"Hashrate red", "Tu hashrate", "Tu parte de la red", "Dificultad red",
                          "Tu dificultad (pool)", "Tu mejor share", "Prob. bloque hoy",
                          "Tiempo esperado", "Ajuste dificultad", "Premio bloque"};
  String values[] = {data.netHashrate, data.myHashrate, data.shareOfNet, data.netDifficulty,
                     data.poolDifficulty, data.bestShare, data.probDay,
                     data.expectedTime, data.nextAdjustment, data.blockReward};
  const int n = sizeof(labels) / sizeof(labels[0]);
  const int top = 22, rowH = 14;
  for (int i = 0; i < n; i++) {
    int y = top + i * rowH + (i * 8) / n; // spread the spare pixels evenly
    if (i % 2 == 0) background.fillRect(0, y, 320, rowH, MP_ROW);
    background.setTextFont(2);
    background.setTextDatum(ML_DATUM);
    background.setTextColor(MP_DIM);
    background.drawString(labels[i], 6, y + rowH / 2, 2);
    background.setTextDatum(MR_DATUM);
    uint16_t c = MP_TEXT;
    if (i == 1 || i == 4 || i == 5) c = MP_ACCENT;              // your numbers
    if (i == 8 && data.nextAdjustment != "--")
      c = data.nextAdjustment.startsWith("-") ? 0x3E69 : 0xD9A8;  // easier = green, harder = red (mempool colours)
    background.setTextColor(c);
    background.drawString(values[i].c_str(), 314, y + rowH / 2, 2);
  }

  background.pushSprite(0, 0);
}

void tDisplay_LoadingScreen(void)
{
  tft.fillScreen(TFT_BLACK);
  tft.pushImage(0, 0, initWidth, initHeight, initScreen);
  tft.setTextColor(TFT_BLACK);
  tft.drawString(CURRENT_VERSION, 24, 147, FONT2);
}

void tDisplay_SetupScreen(void)
{
  tft.pushImage(0, 0, setupModeWidth, setupModeHeight, setupModeScreen);
}

void tDisplay_AnimateCurrentScreen(unsigned long frame)
{
}

void tDisplay_DoLedStuff(unsigned long frame)
{
}

// custom: only our two screens rotate. Available too: tDisplay_MyScreen, tDisplay_MinerScreen,
// tDisplay_ClockScreen, tDisplay_GlobalHashScreen, tDisplay_BTCprice (add them here to bring them back)
CyclicScreenFunction tDisplayCyclicScreens[] = {tDisplay_MempoolScreen, tDisplay_VsNetScreen};

DisplayDriver tDisplayDriver = {
    tDisplay_Init,
    tDisplay_AlternateScreenState,
    tDisplay_AlternateRotation,
    tDisplay_LoadingScreen,
    tDisplay_SetupScreen,
    tDisplayCyclicScreens,
    tDisplay_AnimateCurrentScreen,
    tDisplay_DoLedStuff,
    SCREENS_ARRAY_SIZE(tDisplayCyclicScreens),
    0,
    WIDTH,
    HEIGHT};
#endif
