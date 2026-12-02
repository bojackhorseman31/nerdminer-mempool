#include <Arduino.h>
#include <WiFi.h>
#include "mbedtls/md.h"
#include "HTTPClient.h"
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <list>
#include "mining.h"
#include "utils.h"
#include "monitor.h"
#include "drivers/storage/storage.h"
#include "drivers/devices/device.h"

extern uint32_t templates;
extern uint32_t hashes;
extern uint32_t Mhashes;
extern uint32_t totalKHashes;
extern uint32_t elapsedKHs;
extern uint64_t upTime;

extern uint32_t shares; // increase if blockhash has 32 bits of zeroes
extern uint32_t valids; // increased if blockhash <= targethalfshares

extern double best_diff; // track best diff
extern double best_diff_today; // custom: best diff since local midnight
extern double pool_difficulty_shown; // custom

extern monitor_data mMonitor;

//from saved config
extern TSettings Settings; 
bool invertColors = false;

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "europe.pool.ntp.org", 3600, 60000);
unsigned int bitcoin_price=0;
String current_block = "793261";
global_data gData;
pool_data pData;
String poolAPIUrl;


void setup_monitor(void){
    /******** TIME ZONE SETTING *****/

    timeClient.begin();
    
    // Adjust offset depending on your zone
    // GMT +2 in seconds (zona horaria de Europa Central)
    timeClient.setTimeOffset(3600 * Settings.Timezone);

    Serial.println("TimeClient setup done");
#ifdef SCREEN_WORKERS_ENABLE
    poolAPIUrl = getPoolAPIUrl();
    Serial.println("poolAPIUrl: " + poolAPIUrl);
#endif
}

unsigned long mGlobalUpdate =0;

void updateGlobalData(void){
    
    if((mGlobalUpdate == 0) || (millis() - mGlobalUpdate > UPDATE_Global_min * 60 * 1000)){
    
        if (WiFi.status() != WL_CONNECTED) return;
            
        //Make first API call to get global hash and current difficulty
        HTTPClient http;
        http.setTimeout(10000);
        try {
        http.begin(getGlobalHash);
        int httpCode = http.GET();

        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            
            StaticJsonDocument<1024> doc;
            deserializeJson(doc, payload);
            String temp = "";
            if (doc.containsKey("currentHashrate")) temp = String(doc["currentHashrate"].as<float>());
            if(temp.length()>18 + 3) //Exahashes more than 18 digits + 3 digits decimals
              gData.globalHash = temp.substring(0,temp.length()-18 - 3);
            if (doc.containsKey("currentDifficulty")) gData.difficultyNum = doc["currentDifficulty"].as<double>();
            if (doc.containsKey("currentHashrate")) gData.hashrateNum = doc["currentHashrate"].as<double>();
            if (doc.containsKey("currentDifficulty")) temp = String(doc["currentDifficulty"].as<float>());
            if(temp.length()>10 + 3){ //Terahash more than 10 digits + 3 digit decimals
              temp = temp.substring(0,temp.length()-10 - 3);
              gData.difficulty = temp.substring(0,temp.length()-2) + "." + temp.substring(temp.length()-2,temp.length()) + "T";
            }
            doc.clear();

            mGlobalUpdate = millis();
        }
        http.end();

      
        // custom: next difficulty adjustment
        http.begin(getDifficulty);
        httpCode = http.GET();
        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            StaticJsonDocument<1024> doc;
            if (!deserializeJson(doc, payload)) {
              gData.adjChangePct = doc["difficultyChange"] | 0.0f;
              gData.adjRemainingBlocks = doc["remainingBlocks"] | 0L;
            }
        }
        http.end();

        //Make third API call to get fees
        http.begin(getFees);
        httpCode = http.GET();

        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            
            StaticJsonDocument<1024> doc;
            deserializeJson(doc, payload);
            String temp = "";
            if (doc.containsKey("halfHourFee")) gData.halfHourFee = doc["halfHourFee"].as<int>();
#ifdef SCREEN_FEES_ENABLE
            if (doc.containsKey("fastestFee"))  gData.fastestFee = doc["fastestFee"].as<int>();
            if (doc.containsKey("hourFee"))     gData.hourFee = doc["hourFee"].as<int>();
            if (doc.containsKey("economyFee"))  gData.economyFee = doc["economyFee"].as<int>();
            if (doc.containsKey("minimumFee"))  gData.minimumFee = doc["minimumFee"].as<int>();
#endif
            doc.clear();

            mGlobalUpdate = millis();
        }
        
        http.end();
        } catch(...) {
          Serial.println("Global data HTTP error caught");
          http.end();
        }
    }
}

unsigned long mHeightUpdate = 0;

String getBlockHeight(void){
    
    if((mHeightUpdate == 0) || (millis() - mHeightUpdate > UPDATE_Height_min * 60 * 1000)){
    
        if (WiFi.status() != WL_CONNECTED) return current_block;
            
        HTTPClient http;
        http.setTimeout(10000);
        try {
        http.begin(getHeightAPI);
        int httpCode = http.GET();

        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();
            payload.trim();

            current_block = payload;

            mHeightUpdate = millis();
        }        
        http.end();
        } catch(...) {
          Serial.println("Height HTTP error caught");
          http.end();
        }
    }
  
  return current_block;
}

unsigned long mBTCUpdate = 0;

String getBTCprice(void){
    
    if((mBTCUpdate == 0) || (millis() - mBTCUpdate > UPDATE_BTC_min * 60 * 1000)){
    
        if (WiFi.status() != WL_CONNECTED) {
            static char price_buffer[16];
            snprintf(price_buffer, sizeof(price_buffer), "$%u", bitcoin_price);
            return String(price_buffer);
        }
        
        HTTPClient http;
        http.setTimeout(10000);
        bool priceUpdated = false;

        try {
        http.begin(getBTCAPI);
        int httpCode = http.GET();

        if (httpCode == HTTP_CODE_OK) {
            String payload = http.getString();

            StaticJsonDocument<1024> doc;
            deserializeJson(doc, payload);
          
            if (doc.containsKey("bitcoin") && doc["bitcoin"].containsKey("usd")) {
                bitcoin_price = doc["bitcoin"]["usd"];
            }

            doc.clear();

            mBTCUpdate = millis();
        }
        
        http.end();
        } catch(...) {
          Serial.println("BTC price HTTP error caught");
          http.end();
        }
    }  
  
  static char price_buffer[16];
  snprintf(price_buffer, sizeof(price_buffer), "$%u", bitcoin_price);
  return String(price_buffer);
}

unsigned long mTriggerUpdate = 0;
unsigned long initialMillis = millis();
unsigned long initialTime = 0;
unsigned long mPoolUpdate = 0;

void getTime(unsigned long* currentHours, unsigned long* currentMinutes, unsigned long* currentSeconds){
  
  //Check if need an NTP call to check current time
  if((mTriggerUpdate == 0) || (millis() - mTriggerUpdate > UPDATE_PERIOD_h * 60 * 60 * 1000)){ //60 sec. * 60 min * 1000ms
    if(WiFi.status() == WL_CONNECTED) {
        if(timeClient.update()) mTriggerUpdate = millis(); //NTP call to get current time
        initialTime = timeClient.getEpochTime(); // Guarda la hora inicial (en segundos desde 1970)
        Serial.print("TimeClient NTPupdateTime ");
    }
  }

  unsigned long elapsedTime = (millis() - mTriggerUpdate) / 1000; // Tiempo transcurrido en segundos
  unsigned long currentTime = initialTime + elapsedTime; // La hora actual

  // convierte la hora actual en horas, minutos y segundos
  *currentHours = currentTime % 86400 / 3600;
  *currentMinutes = currentTime % 3600 / 60;
  *currentSeconds = currentTime % 60;
}

String getDate(){
  
  unsigned long elapsedTime = (millis() - mTriggerUpdate) / 1000; // Tiempo transcurrido en segundos
  unsigned long currentTime = initialTime + elapsedTime; // La hora actual

  // Convierte la hora actual (epoch time) en una estructura tm
  struct tm *tm = localtime((time_t *)&currentTime);

  int year = tm->tm_year + 1900; // tm_year es el número de años desde 1900
  int month = tm->tm_mon + 1;    // tm_mon es el mes del año desde 0 (enero) hasta 11 (diciembre)
  int day = tm->tm_mday;         // tm_mday es el día del mes

  char currentDate[20];
  sprintf(currentDate, "%02d/%02d/%04d", tm->tm_mday, tm->tm_mon + 1, tm->tm_year + 1900);

  return String(currentDate);
}

String getTime(void){
  unsigned long currentHours, currentMinutes, currentSeconds;
  getTime(&currentHours, &currentMinutes, &currentSeconds);

  char LocalHour[10];
  sprintf(LocalHour, "%02d:%02d", currentHours, currentMinutes);
  
  String mystring(LocalHour);
  return LocalHour;
}

enum EHashRateScale
{
  HashRateScale_99KH,
  HashRateScale_999KH,
  HashRateScale_9MH
};

static EHashRateScale s_hashrate_scale = HashRateScale_99KH;
static uint32_t s_skip_first = 3;
static double s_top_hashrate = 0.0;

static std::list<double> s_hashrate_avg_list;
static double s_hashrate_summ = 0.0;
static uint8_t s_hashrate_recalc = 0;

String getCurrentHashRate(unsigned long mElapsed)
{
  double hashrate = (double)elapsedKHs * 1000.0 / (double)mElapsed;

  s_hashrate_summ += hashrate;
  s_hashrate_avg_list.push_back(hashrate);
  if (s_hashrate_avg_list.size() > 10)
  {
    s_hashrate_summ -= s_hashrate_avg_list.front();
    s_hashrate_avg_list.pop_front();
  }

  ++s_hashrate_recalc;
  if (s_hashrate_recalc == 0)
  {
    s_hashrate_summ = 0.0;
    for (auto itt = s_hashrate_avg_list.begin(); itt != s_hashrate_avg_list.end(); ++itt)
      s_hashrate_summ += *itt;
  }

  double avg_hashrate = s_hashrate_summ / (double)s_hashrate_avg_list.size();
  if (avg_hashrate < 0.0)
    avg_hashrate = 0.0;

  if (s_skip_first > 0)
  {
    s_skip_first--;
  } else
  {
    if (avg_hashrate > s_top_hashrate)
    {
      s_top_hashrate = avg_hashrate;
      if (avg_hashrate > 999.9)
        s_hashrate_scale = HashRateScale_9MH;
      else if (avg_hashrate > 99.9)
        s_hashrate_scale = HashRateScale_999KH;
    }
  }

  switch (s_hashrate_scale)
  {
    case HashRateScale_99KH:
      return String(avg_hashrate, 2);
    case HashRateScale_999KH:
      return String(avg_hashrate, 1);
    default:
      return String((int)avg_hashrate );
  }
}

mining_data getMiningData(unsigned long mElapsed)
{
  mining_data data;

  char best_diff_string[16] = {0};
  suffix_string(best_diff, best_diff_string, 16, 0);

  char timeMining[15] = {0};
  uint64_t tm = upTime;
  int secs = tm % 60;
  tm /= 60;
  int mins = tm % 60;
  tm /= 60;
  int hours = tm % 24;
  int days = tm / 24;
  sprintf(timeMining, "%01d  %02d:%02d:%02d", days, hours, mins, secs);

  data.completedShares = shares;
  data.totalMHashes = Mhashes;
  data.totalKHashes = totalKHashes;
  data.currentHashRate = getCurrentHashRate(mElapsed);
  data.templates = templates;
  data.bestDiff = best_diff_string;
  data.timeMining = timeMining;
  data.valids = valids;
  data.temp = String(temperatureRead(), 0);
  data.currentTime = getTime();

  return data;
}

clock_data getClockData(unsigned long mElapsed)
{
  clock_data data;

  data.completedShares = shares;
  data.totalKHashes = totalKHashes;
  data.currentHashRate = getCurrentHashRate(mElapsed);
  data.btcPrice = getBTCprice();
  data.blockHeight = getBlockHeight();
  data.currentTime = getTime();
  data.currentDate = getDate();

  return data;
}

clock_data_t getClockData_t(unsigned long mElapsed)
{
  clock_data_t data;

  data.valids = valids;
  data.currentHashRate = getCurrentHashRate(mElapsed);
  getTime(&data.currentHours, &data.currentMinutes, &data.currentSeconds);

  return data;
}

coin_data getCoinData(unsigned long mElapsed)
{
  coin_data data;

  updateGlobalData(); // Update gData vars asking mempool APIs

  data.completedShares = shares;
  data.totalKHashes = totalKHashes;
  data.currentHashRate = getCurrentHashRate(mElapsed);
  data.btcPrice = getBTCprice();
  data.currentTime = getTime();
#ifdef SCREEN_FEES_ENABLE
  data.hourFee = String(gData.hourFee);
  data.fastestFee = String(gData.fastestFee);
  data.economyFee = String(gData.economyFee);
  data.minimumFee = String(gData.minimumFee);
#endif
  data.halfHourFee = String(gData.halfHourFee) + " sat/vB";
  data.netwrokDifficulty = gData.difficulty;
  data.globalHashRate = gData.globalHash;
  data.blockHeight = getBlockHeight();

  unsigned long currentBlock = data.blockHeight.toInt();
  unsigned long remainingBlocks = (((currentBlock / HALVING_BLOCKS) + 1) * HALVING_BLOCKS) - currentBlock;
  data.progressPercent = (HALVING_BLOCKS - remainingBlocks) * 100 / HALVING_BLOCKS;
  data.remainingBlocks = String(remainingBlocks) + " BLOCKS";

  return data;
}

String getPoolAPIUrl(void) {
    poolAPIUrl = String(getPublicPool);
    if (Settings.PoolAddress == "public-pool.io") {
        poolAPIUrl = "https://public-pool.io:40557/api/client/";
    } 
    else {
        if (Settings.PoolAddress == "pool.nerdminers.org") {
            poolAPIUrl = "https://pool.nerdminers.org/users/";
        }
        else {
            switch (Settings.PoolPort) {
                case 3333:
                    if (Settings.PoolAddress == "pool.sethforprivacy.com")
                        poolAPIUrl = "https://pool.sethforprivacy.com/api/client/";
                    if (Settings.PoolAddress == "pool.solomining.de")
                        poolAPIUrl = "https://pool.solomining.de/api/client/";
                    // Add more cases for other addresses with port 3333 if needed
                    break;
                case 2018:
                    // Local instance of public-pool.io on Umbrel or Start9
                    poolAPIUrl = "http://" + Settings.PoolAddress + ":2019/api/client/";
                    break;
                default:
                    poolAPIUrl = String(getPublicPool);
                    break;
            }
        }
    }
    return poolAPIUrl;
}

pool_data getPoolData(void){
    //pool_data pData;    
    if((mPoolUpdate == 0) || (millis() - mPoolUpdate > UPDATE_POOL_min * 60 * 1000)){      
        if (WiFi.status() != WL_CONNECTED) return pData;            
        //Make first API call to get global hash and current difficulty
        HTTPClient http;
        http.setTimeout(10000);        
        try {          
          String btcWallet = Settings.BtcWallet;
          // Serial.println(btcWallet);
          if (btcWallet.indexOf(".")>0) btcWallet = btcWallet.substring(0,btcWallet.indexOf("."));
#ifdef SCREEN_WORKERS_ENABLE
          Serial.println("Pool API : " + poolAPIUrl+btcWallet);
          http.begin(poolAPIUrl+btcWallet);
#else
          http.begin(String(getPublicPool)+btcWallet);
#endif
          int httpCode = http.GET();
          if (httpCode == HTTP_CODE_OK) {
              String payload = http.getString();
              // Serial.println(payload);
              StaticJsonDocument<300> filter;
              filter["bestDifficulty"] = true;
              filter["workersCount"] = true;
              filter["workers"][0]["sessionId"] = true;
              filter["workers"][0]["hashRate"] = true;
              StaticJsonDocument<2048> doc;
              deserializeJson(doc, payload, DeserializationOption::Filter(filter));
              //Serial.println(serializeJsonPretty(doc, Serial));
              if (doc.containsKey("workersCount")) pData.workersCount = doc["workersCount"].as<int>();
              const JsonArray& workers = doc["workers"].as<JsonArray>();
              float totalhashs = 0;
              for (const JsonObject& worker : workers) {
                totalhashs += worker["hashRate"].as<double>();
                /* Serial.print(worker["sessionId"].as<String>()+": ");
                Serial.print(" - "+worker["hashRate"].as<String>()+": ");
                Serial.println(totalhashs); */
              }
              char totalhashs_s[16] = {0};
              suffix_string(totalhashs, totalhashs_s, 16, 0);
              pData.workersHash = String(totalhashs_s);

              double temp;
              if (doc.containsKey("bestDifficulty")) {
              temp = doc["bestDifficulty"].as<double>();            
              char best_diff_string[16] = {0};
              suffix_string(temp, best_diff_string, 16, 0);
              pData.bestDifficulty = String(best_diff_string);
              }
              doc.clear();
              mPoolUpdate = millis();
              Serial.println("\n####### Pool Data OK!");               
          } else {
              Serial.println("\n####### Pool Data HTTP Error!");    
              /* Serial.println(httpCode);
              String payload = http.getString();
              Serial.println(payload); */
              // mPoolUpdate = millis();
              pData.bestDifficulty = "P";
              pData.workersHash = "E";
              pData.workersCount = 0;
              http.end();
              return pData; 
          }
          http.end();
        } catch(...) {
          Serial.println("####### Pool Error!");          
          // mPoolUpdate = millis();
          pData.bestDifficulty = "P";
          pData.workersHash = "Error";
          pData.workersCount = 0;
          http.end();
          return pData;
        } 
    }
    return pData;
}

// ---------------------------------------------------------------------------
// Custom "Mi minero" screen data
// ---------------------------------------------------------------------------

// Reset the daily best share when the local day changes (needs NTP time)
static long lastLocalDay = -1;
static void checkDayRollover(void)
{
  unsigned long epoch = timeClient.getEpochTime(); // already includes timezone offset
  if (epoch < 1700000000UL) return;                // NTP not synced yet
  long today = (long)(epoch / 86400UL);
  if (lastLocalDay == -1) { lastLocalDay = today; return; }
  if (today != lastLocalDay) {
    lastLocalDay = today;
    best_diff_today = 0.0;
  }
}

my_data getMyData(unsigned long mElapsed)
{
  my_data data;

  updateGlobalData(); // network difficulty from mempool.space
  checkDayRollover();

  char buf[16] = {0};

  data.btcPrice = getBTCprice();
  data.currentHashRate = getCurrentHashRate(mElapsed);

  suffix_string(best_diff_today, buf, 16, 0);
  data.bestToday = buf;

  memset(buf, 0, sizeof(buf));
  suffix_string(best_diff, buf, 16, 0);
  data.bestAll = buf;

  if (best_diff > 0.0 && gData.difficultyNum > 0.0) {
    memset(buf, 0, sizeof(buf));
    suffix_string(gData.difficultyNum / best_diff, buf, 16, 0);
    data.distance = String("x") + buf;
  } else {
    data.distance = "--";
  }

  uint64_t tm = upTime;
  int mins = (tm / 60) % 60;
  int hours = (tm / 3600) % 24;
  int days = tm / 86400;
  char timeMining[16] = {0};
  snprintf(timeMining, sizeof(timeMining), "%dd %02dh%02dm", days, hours, mins);
  data.timeMining = timeMining;

  data.currentTime = getTime();
  return data;
}


// ---------------------------------------------------------------------------
// Custom helpers + "Tu vs la red" screen data
// ---------------------------------------------------------------------------
static String formatHashrate(double hs)
{
  if (hs <= 0) return "--";
  const char *units[] = {"H/s", "KH/s", "MH/s", "GH/s", "TH/s", "PH/s", "EH/s", "ZH/s"};
  int u = 0;
  while (hs >= 1000.0 && u < 7) { hs /= 1000.0; u++; }
  return String(hs, hs < 10 ? 2 : (hs < 100 ? 1 : 0)) + " " + units[u];
}

static String formatSci(double v)
{
  if (v <= 0) return "--";
  if (v < 1000) return String(v, 1);
  int e = (int)floor(log10(v));
  return String(v / pow(10, e), 1) + "e" + String(e);
}

vsnet_data getVsNetData(unsigned long mElapsed)
{
  vsnet_data data;
  updateGlobalData();

  double myKHs = getCurrentHashRate(mElapsed).toFloat();
  double myHs = myKHs * 1000.0;
  double netHs = gData.hashrateNum;
  double D = gData.difficultyNum;
  char buf[16] = {0};

  data.netHashrate = formatHashrate(netHs);
  data.myHashrate = formatHashrate(myHs);
  data.shareOfNet = (myHs > 0 && netHs > 0) ? String("1 : ") + formatSci(netHs / myHs) : String("--");

  suffix_string(D, buf, 16, 0);
  data.netDifficulty = D > 0 ? String(buf) : String("--");
  memset(buf, 0, sizeof(buf));
  suffix_string(pool_difficulty_shown, buf, 16, 0);
  if (pool_difficulty_shown <= 0) data.poolDifficulty = "--";
  else if (pool_difficulty_shown < 1.0) data.poolDifficulty = String(pool_difficulty_shown, 5);
  else data.poolDifficulty = String(buf);
  memset(buf, 0, sizeof(buf));
  suffix_string(best_diff, buf, 16, 0);
  data.bestShare = buf;

  // P(block per hash) = 1 / (D * 2^32)
  if (myHs > 0 && D > 0) {
    double hashesPerBlock = D * 4294967296.0;
    double pDay = myHs * 86400.0 / hashesPerBlock;
    data.probDay = String("1 in ") + formatSci(1.0 / pDay);
    double years = hashesPerBlock / myHs / 31557600.0;
    double universes = years / 13.8e9;
    if (universes >= 1.0) data.expectedTime = String(universes, 1) + "x universe age";
    else data.expectedTime = formatSci(years) + " yrs";
  } else {
    data.probDay = "--";
    data.expectedTime = "--";
  }

  if (gData.adjRemainingBlocks > 0) {
    data.nextAdjustment = String(gData.adjChangePct >= 0 ? "+" : "") + String(gData.adjChangePct, 1) +
                          "% in " + String(gData.adjRemainingBlocks) + " blks";
  } else {
    data.nextAdjustment = "--";
  }

  data.btcPrice = getBTCprice();
  long price = data.btcPrice.substring(1).toInt();
  data.blockReward = "3.125 BTC";
  if (price > 0) data.blockReward += " $" + String((long)(3.125 * price / 1000.0 + 0.5)) + "k";

  data.currentTime = getTime();
  return data;
}

// ---------------------------------------------------------------------------
// Custom "Mempool" screen data (mempool.space API)
// ---------------------------------------------------------------------------
static mempool_data mpData = {};
static unsigned long mMempoolUpdate = 0;

static void updateMempoolData(void)
{
  if (mMempoolUpdate != 0 && millis() - mMempoolUpdate < UPDATE_MEMPOOL_sec * 1000UL) return;
  if (WiFi.status() != WL_CONNECTED) return;
  mMempoolUpdate = millis();

  HTTPClient http;
  http.setTimeout(10000);
  http.useHTTP10(true); // plain (non-chunked) body so we can parse the stream directly

  // 1) Projected (pending) blocks
  if (http.begin(getMempoolBlocksAPI)) {
    if (http.GET() == HTTP_CODE_OK) {
      StaticJsonDocument<256> filter;
      filter[0]["nTx"] = true;
      filter[0]["medianFee"] = true;
      filter[0]["feeRange"] = true;
      DynamicJsonDocument doc(6144);
      if (!deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter))) {
        JsonArray arr = doc.as<JsonArray>();
        mpData.totalPendingBlocks = arr.size();
        int n = 0;
        for (JsonObject b : arr) {
          if (n >= MEMPOOL_BLOCKS_SHOWN) break;
          JsonArray range = b["feeRange"].as<JsonArray>();
          mpData.pending[n].nTx = b["nTx"] | 0;
          mpData.pending[n].medianFee = b["medianFee"] | 0.0f;
          mpData.pending[n].feeLow = range.size() ? range[0].as<float>() : 0.0f;
          mpData.pending[n].feeHigh = range.size() ? range[range.size() - 1].as<float>() : 0.0f;
          n++;
        }
        mpData.nPending = n;
      }
    }
    http.end();
  }

  // 2) Latest mined blocks (payload is big: filter hard)
  if (http.begin(getRecentBlocksAPI)) {
    if (http.GET() == HTTP_CODE_OK) {
      StaticJsonDocument<256> filter;
      filter[0]["height"] = true;
      filter[0]["timestamp"] = true;
      filter[0]["tx_count"] = true;
      filter[0]["extras"]["medianFee"] = true;
      DynamicJsonDocument doc(4096);
      if (!deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter))) {
        int n = 0;
        for (JsonObject b : doc.as<JsonArray>()) {
          if (n >= MEMPOOL_BLOCKS_SHOWN) break;
          mpData.mined[n].height = b["height"] | 0L;
          mpData.mined[n].timestamp = b["timestamp"] | 0UL;
          mpData.mined[n].txCount = b["tx_count"] | 0;
          mpData.mined[n].medianFee = b["extras"]["medianFee"] | 0.0f;
          n++;
        }
        mpData.nMined = n;
      }
    }
    http.end();
  }

  // 3) Recommended fees
  if (http.begin(getRecommendedFeesAPI)) {
    if (http.GET() == HTTP_CODE_OK) {
      StaticJsonDocument<256> doc;
      if (!deserializeJson(doc, http.getStream())) {
        mpData.feeEconomy = doc["economyFee"] | 0.0f;
        mpData.feeLow     = doc["hourFee"] | 0.0f;
        mpData.feeMedium  = doc["halfHourFee"] | 0.0f;
        mpData.feeHigh    = doc["fastestFee"] | 0.0f;
      }
    }
    http.end();
  }
}

mempool_data getMempoolData(unsigned long mElapsed)
{
  updateMempoolData();
  mempool_data data = mpData;

  unsigned long epoch = timeClient.getEpochTime();          // local time
  long offset = 3600L * Settings.Timezone;
  data.nowUtc = (epoch > 1700000000UL) ? (unsigned long)(epoch - offset) : 0;
  data.btcPrice = getBTCprice();
  updateGlobalData();
  data.netHashrate = formatHashrate(gData.hashrateNum);
  data.myHashrate = getCurrentHashRate(mElapsed) + " KH/s";
  char buf[16] = {0};
  suffix_string(gData.difficultyNum, buf, 16, 0);
  data.netDifficulty = gData.difficultyNum > 0 ? String(buf) : String("--");
  memset(buf, 0, sizeof(buf));
  suffix_string(best_diff, buf, 16, 0);
  data.bestShare = buf;
  data.currentTime = getTime();
  return data;
}

// ---------------------------------------------------------------------------
// Custom "Pools", "Hashrate y dificultad" and "Lightning" screens (mempool.space)
// ---------------------------------------------------------------------------
static pools_data poolsCache = {};
static unsigned long mPoolsUpdate = 0;

static void updatePoolsData(void)
{
  if (mPoolsUpdate != 0 && millis() - mPoolsUpdate < 30UL * 60 * 1000) return;
  if (WiFi.status() != WL_CONNECTED) return;
  mPoolsUpdate = millis();

  HTTPClient http;
  http.setTimeout(10000);
  http.useHTTP10(true);
  if (http.begin("https://mempool.space/api/v1/mining/pools/1w")) {
    if (http.GET() == HTTP_CODE_OK) {
      StaticJsonDocument<256> filter;
      filter["pools"][0]["name"] = true;
      filter["pools"][0]["blockCount"] = true;
      filter["blockCount"] = true;
      filter["lastEstimatedHashrate1w"] = true;
      DynamicJsonDocument doc(8192);
      if (!deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter))) {
        pools_data p = {};
        p.totalBlocks = doc["blockCount"] | 0;
        p.hashrate1w = doc["lastEstimatedHashrate1w"] | 0.0;
        // collect, then keep the biggest POOLS_TOP (API is usually sorted, but don't rely on it)
        for (JsonObject o : doc["pools"].as<JsonArray>()) {
          int b = o["blockCount"] | 0;
          const char *nm = o["name"] | "?";
          int pos = p.nTop;
          if (p.nTop < POOLS_TOP) p.nTop++;
          else if (b <= p.top[POOLS_TOP - 1].blocks) { p.otherBlocks += b; continue; }
          else { p.otherBlocks += p.top[POOLS_TOP - 1].blocks; pos = POOLS_TOP - 1; }
          while (pos > 0 && p.top[pos - 1].blocks < b) { p.top[pos] = p.top[pos - 1]; pos--; }
          strlcpy(p.top[pos].name, nm, sizeof(p.top[pos].name));
          p.top[pos].blocks = b;
        }
        poolsCache = p;
      }
    }
    http.end();
  }
}

pools_data getPoolsData(void)
{
  updatePoolsData();
  pools_data d = poolsCache;
  d.btcPrice = getBTCprice();
  d.currentTime = getTime();
  return d;
}

static float hrBuf[HR_MAX_POINTS];
static float diffBuf[DIFF_MAX_POINTS];
static uint32_t diffTimeBuf[DIFF_MAX_POINTS];
static hashchart_data hcCache = {};
static unsigned long mHashChartUpdate = 0;

static void updateHashChartData(void)
{
  if (mHashChartUpdate != 0 && millis() - mHashChartUpdate < 60UL * 60 * 1000) return;
  if (WiFi.status() != WL_CONNECTED) return;
  mHashChartUpdate = millis();

  HTTPClient http;
  http.setTimeout(15000);
  http.useHTTP10(true);
  if (http.begin("https://mempool.space/api/v1/mining/hashrate/1y")) {
    if (http.GET() == HTTP_CODE_OK) {
      StaticJsonDocument<256> filter;
      filter["hashrates"][0]["timestamp"] = true;
      filter["hashrates"][0]["avgHashrate"] = true;
      filter["difficulty"][0]["time"] = true;
      filter["difficulty"][0]["difficulty"] = true;
      filter["currentDifficulty"] = true;
      DynamicJsonDocument doc(32768); // ~365 points; goes to PSRAM on the T-Display S3
      if (!deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter))) {
        int n = 0;
        for (JsonObject o : doc["hashrates"].as<JsonArray>()) {
          if (n >= HR_MAX_POINTS) break;
          uint32_t ts = o["timestamp"] | 0UL;
          if (n == 0) hcCache.tsFirst = ts;
          hcCache.tsLast = ts;
          hrBuf[n++] = (float)(o["avgHashrate"].as<double>() / 1e18); // EH/s
        }
        hcCache.nHashrate = n;
        int m = 0;
        for (JsonObject o : doc["difficulty"].as<JsonArray>()) {
          if (m >= DIFF_MAX_POINTS) break;
          diffTimeBuf[m] = o["time"] | 0UL;
          diffBuf[m++] = (float)(o["difficulty"].as<double>() / 1e12); // T
        }
        hcCache.nDiff = m;
        hcCache.difficulty = doc["currentDifficulty"] | 0.0;
      }
    }
    http.end();
  }
}

hashchart_data getHashChartData(void)
{
  updateHashChartData();
  updatePoolsData(); // for the 1-week hashrate figure
  hashchart_data d = hcCache;
  d.hashrate = hrBuf;
  d.diff = diffBuf;
  d.diffTime = diffTimeBuf;
  d.hashrate1w = poolsCache.hashrate1w;
  if (d.difficulty <= 0) d.difficulty = gData.difficultyNum;
  d.btcPrice = getBTCprice();
  d.currentTime = getTime();
  return d;
}

static lightning_data lnCache = {};
static unsigned long mLightningUpdate = 0;

static void updateLightningData(void)
{
  if (mLightningUpdate != 0 && millis() - mLightningUpdate < 60UL * 60 * 1000) return;
  if (WiFi.status() != WL_CONNECTED) return;
  mLightningUpdate = millis();

  HTTPClient http;
  http.setTimeout(10000);
  http.useHTTP10(true);
  if (http.begin("https://mempool.space/api/v1/lightning/statistics/latest")) {
    if (http.GET() == HTTP_CODE_OK) {
      StaticJsonDocument<1024> doc;
      if (!deserializeJson(doc, http.getStream())) {
        JsonObject l = doc["latest"];
        lnCache.capacityBTC = (l["total_capacity"] | 0.0) / 1e8;
        lnCache.nodes = l["node_count"] | 0L;
        lnCache.channels = l["channel_count"] | 0L;
        lnCache.avgFeeRate = l["avg_fee_rate"] | 0;
        lnCache.avgBaseFee = l["avg_base_fee_mtokens"] | 0;
      }
    }
    http.end();
  }
  if (http.begin("https://mempool.space/api/v1/lightning/nodes/countries")) {
    if (http.GET() == HTTP_CODE_OK) {
      StaticJsonDocument<128> filter;
      filter[0]["iso"] = true;
      filter[0]["count"] = true;
      DynamicJsonDocument doc(8192);
      if (!deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter))) {
        // keep the LN_COUNTRIES countries with most nodes, sorted desc
        int n = 0;
        for (JsonObject o : doc.as<JsonArray>()) {
          const char *iso = o["iso"] | "";
          int c = o["count"] | 0;
          if (strlen(iso) != 2) continue;
          int pos = n;
          if (n < LN_COUNTRIES) n++;
          else if (c <= lnCache.countries[LN_COUNTRIES - 1].count) continue;
          else pos = LN_COUNTRIES - 1;
          while (pos > 0 && lnCache.countries[pos - 1].count < c) { lnCache.countries[pos] = lnCache.countries[pos - 1]; pos--; }
          strlcpy(lnCache.countries[pos].iso, iso, 3);
          lnCache.countries[pos].count = c;
        }
        lnCache.nCountries = n;
      }
    }
    http.end();
  }
}

lightning_data getLightningData(void)
{
  updateLightningData();
  lightning_data d = lnCache;
  d.btcPrice = getBTCprice();
  d.currentTime = getTime();
  return d;
}
