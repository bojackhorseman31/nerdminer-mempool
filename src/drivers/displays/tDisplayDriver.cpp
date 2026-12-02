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
#include "worldmap.h"
#include "utils.h"
#include <time.h>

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
// Custom screen: "My miner" (drawn in code, no background image)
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
  background.drawString("MY NERDMINER", 8, 12, GFXFF);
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
  const char *labels[3] = {"Best share today", "All-time best", "Distance to block"};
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

  Serial.printf(">>> [MyScreen] %s KH/s | today %s | best %s | distance %s | uptime %s\n",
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
      when = "+" + String(data.totalPendingBlocks - i - 1) + " blks";
    else
      when = "in ~" + fmtMinutes((i + 1) * 10);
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
      when = fmtMinutes((data.nowUtc - b.timestamp) / 60) + " ago";
    uint16_t c = rgb565(0x4a3d8f), top = rgb565(0x6a5fb5), side = rgb565(0x2f2766);
    drawBlock(x, by, bw, bh, c, top, side, fmtFee(b.medianFee), "", String(b.txCount) + " tx", when);
  }

  // Bottom: network vs me
  const char *titles[2] = {"HASHRATE", "DIFFICULTY"};
  const char *k1[2] = {"Network", "Network"};
  const char *k2[2] = {"You", "Your best"};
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
    background.drawString("Loading mempool...", 160, 72, GFXFF);
  }

  background.pushSprite(0, 0);
}

// ---------------------------------------------------------------------------
// Custom screen: "You vs the network" (summary)
// ---------------------------------------------------------------------------
void tDisplay_VsNetScreen(unsigned long mElapsed)
{
  vsnet_data data = getVsNetData(mElapsed);

  background.fillSprite(MP_BG);
  drawMempoolHeader(data.btcPrice, data.currentTime);

  const char *labels[] = {"Network hashrate", "Your hashrate", "Your share of network", "Network difficulty",
                          "Your pool difficulty", "Your best share", "Block chance today",
                          "Expected time to block", "Next difficulty adj.", "Block reward"};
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

// ---------------------------------------------------------------------------
// Shared helpers for the mempool.space style screens
// ---------------------------------------------------------------------------
static String fmtThousands(long v)
{
  String raw = String(v < 0 ? -v : v), out = "";
  int len = raw.length();
  for (int i = 0; i < len; i++) {
    out += raw[i];
    int left = len - 1 - i;
    if (left > 0 && left % 3 == 0) out += ',';
  }
  return v < 0 ? "-" + out : out;
}

static String fmtHashrateShort(double hs)
{
  if (hs <= 0) return "--";
  const char *units[] = {"H/s", "KH/s", "MH/s", "GH/s", "TH/s", "PH/s", "EH/s", "ZH/s"};
  int u = 0;
  while (hs >= 1000.0 && u < 7) { hs /= 1000.0; u++; }
  return String(hs, hs < 10 ? 2 : (hs < 100 ? 1 : 0)) + " " + units[u];
}

// ---------------------------------------------------------------------------
// Custom screen: "Pools" (mempool.space /mining pie chart, last week)
// ---------------------------------------------------------------------------
static const uint32_t POOL_COLORS[POOLS_TOP] = {0xC42858, 0x8E2BA8, 0x5B37B0, 0x3E4AA8, 0x3A7BD5, 0x3C9BE0, 0x3AA8C4, 0x2F8A78};
#define POOL_OTHER_COLOR 0x4C9E45

void tDisplay_PoolsScreen(unsigned long mElapsed)
{
  pools_data data = getPoolsData();

  background.fillSprite(MP_BG);
  drawMempoolHeader(data.btcPrice, data.currentTime);

  const int cx = 72, cy = 96, rOut = 64, rIn = 30;
  int total = data.totalBlocks > 0 ? data.totalBlocks : 1;

  if (data.nTop == 0) {
    background.setFreeFont(FSS9);
    background.setTextColor(MP_DIM);
    background.setTextDatum(MC_DATUM);
    background.drawString("Loading pools...", 160, 95, GFXFF);
    background.pushSprite(0, 0);
    return;
  }

  // Donut: start at 12 o'clock (180 deg in TFT_eSPI), clockwise
  float acc = 0;
  for (int i = 0; i <= data.nTop; i++) {
    int blocks = (i < data.nTop) ? data.top[i].blocks : data.otherBlocks;
    if (blocks <= 0) continue;
    uint16_t col = (i < data.nTop) ? rgb565(POOL_COLORS[i]) : rgb565(POOL_OTHER_COLOR);
    float span = 360.0f * blocks / total;
    uint32_t a0 = ((uint32_t)(180 + acc + 0.5f)) % 360;
    uint32_t a1 = ((uint32_t)(180 + acc + span + 0.5f)) % 360;
    if (a0 != a1) background.drawArc(cx, cy, rOut, rIn, a0, a1, col, MP_BG, false);
    acc += span;
  }

  // Centre: block count of the week
  background.setTextDatum(MC_DATUM);
  background.setTextColor(MP_TEXT);
  background.setTextFont(2);
  background.drawString(String(data.totalBlocks).c_str(), cx, cy - 4, 2);
  background.setTextFont(1);
  background.setTextColor(MP_DIM);
  background.drawString("blocks", cx, cy + 9, 1);

  // Legend
  int rows = data.nTop + (data.otherBlocks > 0 ? 1 : 0);
  int rowH = rows > 0 ? min(16, 146 / rows) : 16;
  for (int i = 0; i < rows; i++) {
    int y = 24 + i * rowH;
    bool other = (i >= data.nTop);
    int blocks = other ? data.otherBlocks : data.top[i].blocks;
    uint16_t col = other ? rgb565(POOL_OTHER_COLOR) : rgb565(POOL_COLORS[i]);
    background.fillRoundRect(148, y + 4, 8, 8, 2, col);
    background.setTextFont(2);
    background.setTextDatum(TL_DATUM);
    background.setTextColor(0xCE79);
    background.drawString(other ? "Others" : data.top[i].name, 161, y, 2);
    background.setTextDatum(TR_DATUM);
    background.setTextColor(MP_DIM);
    background.drawString(String(blocks).c_str(), 282, y, 2);
    background.setTextColor(MP_TEXT);
    background.drawString((String((100.0f * blocks) / total, 0) + "%").c_str(), 316, y, 2);
  }

  background.pushSprite(0, 0);
}

// ---------------------------------------------------------------------------
// Custom screen: "Hashrate y dificultad" (1 year chart)
// ---------------------------------------------------------------------------
static uint16_t hashrateGradient(float t) // 0 = low (green) .. 1 = high (orange)
{
  if (t < 0) t = 0;
  if (t > 1) t = 1;
  uint8_t r, g, b;
  if (t < 0.5f) { float k = t / 0.5f; r = 124 + k * (253 - 124); g = 179 + k * (216 - 179); b = 66 + k * (53 - 66); }
  else { float k = (t - 0.5f) / 0.5f; r = 253 + k * (251 - 253); g = 216 + k * (140 - 216); b = 53 + k * (0 - 53); }
  return background.color565(r, g, b);
}

void tDisplay_HashrateScreen(unsigned long mElapsed)
{
  hashchart_data data = getHashChartData();

  background.fillSprite(MP_BG);
  drawMempoolHeader(data.btcPrice, data.currentTime);

  // Big numbers
  background.setTextDatum(TC_DATUM);
  background.setTextFont(2);
  background.setTextColor(MP_BLUE);
  background.drawString("Hashrate (1w)", 80, 21, 2);
  background.drawString("Difficulty", 240, 21, 2);
  char buf[16] = {0};
  suffix_string(data.difficulty, buf, 16, 0);
  background.setFreeFont(FSSB12);
  background.setTextColor(MP_TEXT);
  background.drawString(fmtHashrateShort(data.hashrate1w).c_str(), 80, 37, GFXFF);
  background.drawString(data.difficulty > 0 ? buf : "--", 240, 37, GFXFF);

  const int x0 = 34, x1 = 284, y0 = 66, y1 = 152; // plot area
  if (data.nHashrate < 2 || data.tsLast <= data.tsFirst) {
    background.setFreeFont(FSS9);
    background.setTextColor(MP_DIM);
    background.setTextDatum(MC_DATUM);
    background.drawString("Loading chart...", 160, 110, GFXFF);
    background.pushSprite(0, 0);
    return;
  }

  // Scales
  float hMin = 1e30, hMax = 0;
  for (int i = 0; i < data.nHashrate; i++) { hMin = min(hMin, data.hashrate[i]); hMax = max(hMax, data.hashrate[i]); }
  float dMin = 1e30, dMax = 0;
  for (int i = 0; i < data.nDiff; i++) { dMin = min(dMin, data.diff[i]); dMax = max(dMax, data.diff[i]); }
  if (data.nDiff == 0) { dMin = 0; dMax = 1; }
  float hPad = (hMax - hMin) * 0.05f + 1, dPad = (dMax - dMin) * 0.08f + 0.5f;
  hMin -= hPad; hMax += hPad; dMin -= dPad; dMax += dPad;
  float tSpan = (float)(data.tsLast - data.tsFirst);
  auto xOfT = [&](uint32_t t) { return x0 + (int)((x1 - x0) * ((float)((int64_t)t - (int64_t)data.tsFirst) / tSpan)); };
  auto yOfH = [&](float h) { return y1 - (int)((y1 - y0) * (h - hMin) / (hMax - hMin)); };
  auto yOfD = [&](float d) { return y1 - (int)((y1 - y0) * (d - dMin) / (dMax - dMin)); };

  // Grid + axis labels (3 lines)
  background.setTextFont(1);
  for (int g = 0; g < 3; g++) {
    float f = (g + 0.5f) / 3.0f;
    int y = y1 - (int)((y1 - y0) * f);
    for (int x = x0; x < x1; x += 4) background.drawPixel(x, y, 0x31A6);
    float h = hMin + f * (hMax - hMin);
    float d = dMin + f * (dMax - dMin);
    background.setTextColor(MP_DIM);
    background.setTextDatum(MR_DATUM);
    background.drawString((h >= 1000 ? String(h / 1000.0f, 2) + "Z" : String((int)h) + "E").c_str(), x0 - 3, y, 1);
    background.setTextDatum(ML_DATUM);
    background.drawString((String((int)(d + 0.5f)) + "T").c_str(), x1 + 4, y, 1);
  }
  background.drawFastHLine(x0, y1 + 1, x1 - x0, 0x4228);

  // Month labels: every 2 months, like mempool.space
  static const char *MONTHS[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
  time_t t0 = data.tsFirst;
  struct tm tmv;
  gmtime_r(&t0, &tmv);
  int year = tmv.tm_year + 1900, month = tmv.tm_mon + 1; // first month boundary after start
  if (month > 11) { month = 0; year++; }
  for (int k = 0; k < 14; k++) {
    struct tm mb = {};
    mb.tm_year = year - 1900; mb.tm_mon = month; mb.tm_mday = 1;
    time_t mt = mktime(&mb); // TZ on the device is UTC unless configured otherwise
    if ((uint32_t)mt > data.tsLast) break;
    if (month % 2 == 0) {
      int x = xOfT((uint32_t)mt);
      background.drawFastVLine(x, y1 + 1, 3, 0x4228);
      background.setTextDatum(TC_DATUM);
      background.setTextColor(MP_DIM);
      background.drawString(month == 0 ? String(year).c_str() : MONTHS[month], x, y1 + 6, 1);
    }
    month++;
    if (month > 11) { month = 0; year++; }
  }

  // Raw daily hashrate (thin, dim)
  int px = -1, py = -1;
  for (int i = 0; i < data.nHashrate; i++) {
    int x = x0 + (x1 - x0) * i / (data.nHashrate - 1);
    int y = yOfH(data.hashrate[i]);
    if (px >= 0) background.drawLine(px, py, x, y, 0x6B20);
    px = x; py = y;
  }

  // Difficulty: step line
  if (data.nDiff > 0) {
    uint16_t pink = 0xE8EC;
    int prevY = yOfD(data.diff[0]);
    int prevX = max(x0, xOfT(data.diffTime[0]));
    if (data.diffTime[0] > data.tsFirst) background.drawFastHLine(x0, prevY, prevX - x0, pink); // extend to the left
    for (int i = 1; i < data.nDiff; i++) {
      int x = constrain(xOfT(data.diffTime[i]), x0, x1);
      int y = yOfD(data.diff[i]);
      background.drawFastHLine(prevX, prevY, x - prevX + 1, pink);
      background.drawFastHLine(prevX, prevY + 1, x - prevX + 1, pink);
      background.drawFastVLine(x, min(prevY, y), abs(y - prevY) + 2, pink);
      prevX = x; prevY = y;
    }
    background.drawFastHLine(prevX, prevY, x1 - prevX, pink);
    background.drawFastHLine(prevX, prevY + 1, x1 - prevX, pink);
  }

  // Moving average (14 days), coloured by level, 2 px thick
  const int MA = 14;
  px = -1; py = -1;
  float sum = 0;
  for (int i = 0; i < data.nHashrate; i++) {
    sum += data.hashrate[i];
    if (i >= MA) sum -= data.hashrate[i - MA];
    int nAvg = min(i + 1, MA);
    float avg = sum / nAvg;
    int x = x0 + (x1 - x0) * i / (data.nHashrate - 1);
    int y = yOfH(avg);
    if (px >= 0) {
      uint16_t c = hashrateGradient((avg - hMin) / (hMax - hMin));
      background.drawLine(px, py, x, y, c);
      background.drawLine(px, py - 1, x, y - 1, c);
    }
    px = x; py = y;
  }

  background.pushSprite(0, 0);
}

// ---------------------------------------------------------------------------
// Custom screen: "Lightning" (node map + network stats)
// ---------------------------------------------------------------------------
static bool countryPos(const char *iso, int &x, int &y)
{
  const int mx = 16, my = 21;          // map origin
  const float sx = 288.0f / 360.0f;    // px per degree lon
  const float sy = 102.0f / (WMAP_LAT_TOP - WMAP_LAT_BOTTOM);
  for (int i = 0; i < COUNTRY_POS_COUNT; i++) {
    country_pos c;
    memcpy_P(&c, &COUNTRY_POS[i], sizeof(c));
    if (c.iso[0] == iso[0] && c.iso[1] == iso[1]) {
      x = mx + (int)((c.lon + 180) * sx);
      y = my + (int)((WMAP_LAT_TOP - c.lat) * sy);
      return true;
    }
  }
  return false;
}

void tDisplay_LightningScreen(unsigned long mElapsed)
{
  lightning_data data = getLightningData();

  background.fillSprite(TFT_BLACK);

  // Dotted world map (3 px grid)
  const int mx = 16, my = 21;
  for (int r = 0; r < WMAP_ROWS; r++)
    for (int c = 0; c < WMAP_COLS; c++) {
      int bit = r * WMAP_COLS + c;
      if (pgm_read_byte(&WORLD_DOTS[bit >> 3]) & (0x80 >> (bit & 7)))
        background.fillRect(mx + c * 3, my + r * 3, 2, 2, 0x2124);
    }

  // Connections: every country to the 5 biggest hubs, faint blue
  int hubs = min(5, data.nCountries);
  int hx[5], hy[5];
  bool hok[5];
  for (int h = 0; h < hubs; h++) hok[h] = countryPos(data.countries[h].iso, hx[h], hy[h]);
  for (int i = 0; i < data.nCountries; i++) {
    int x, y;
    if (!countryPos(data.countries[i].iso, x, y)) continue;
    int links = (i < 12) ? hubs : 2;
    for (int h = 0; h < links; h++) {
      if (h == i || !hok[h]) continue;
      uint8_t alpha = (i < 12) ? 70 : 40;
      background.drawLine(x, y, hx[h], hy[h], background.alphaBlend(alpha, 0x7DFF, TFT_BLACK));
    }
  }
  // Nodes: glow + white core, size by node count
  for (int i = data.nCountries - 1; i >= 0; i--) {
    int x, y;
    if (!countryPos(data.countries[i].iso, x, y)) continue;
    int r = 1 + (int)(sqrtf((float)data.countries[i].count) / 14.0f);
    background.fillCircle(x, y, r + 2, background.alphaBlend(60, 0x7DFF, TFT_BLACK));
    background.fillCircle(x, y, r, TFT_WHITE);
  }

  drawMempoolHeader(data.btcPrice, data.currentTime);

  // Stats row
  const char *labels[4] = {"Capacity", "Nodes", "Channels", "Avg fee"};
  String values[4] = {fmtThousands((long)(data.capacityBTC + 0.5)), fmtThousands(data.nodes),
                      fmtThousands(data.channels), String(data.avgFeeRate)};
  const char *units[4] = {"BTC", "", "", "ppm"};
  background.fillRect(0, 126, 320, 44, MP_BG);
  for (int i = 0; i < 4; i++) {
    int cx = 40 + i * 80;
    background.setTextDatum(TC_DATUM);
    background.setTextFont(2);
    background.setTextColor(MP_BLUE);
    background.drawString(labels[i], cx, 127, 2);
    background.setFreeFont(FSSB9);
    background.setTextColor(MP_TEXT);
    background.drawString(data.nodes > 0 ? values[i].c_str() : "--", cx, 142, GFXFF);
    if (units[i][0]) {
      background.setTextFont(1);
      background.setTextColor(MP_DIM);
      background.drawString(units[i], cx, 160, 1);
    }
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
CyclicScreenFunction tDisplayCyclicScreens[] = {tDisplay_MempoolScreen, tDisplay_PoolsScreen, tDisplay_HashrateScreen,
                                                tDisplay_LightningScreen, tDisplay_VsNetScreen};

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
