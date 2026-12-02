#ifndef MONITOR_API_H
#define MONITOR_API_H

#include <Arduino.h>

// Monitor states
#define SCREEN_MINING   0
#define SCREEN_CLOCK    1
#define SCREEN_GLOBAL   2
#define NO_SCREEN       3   //Used when board has no TFT

//Time update period
#define UPDATE_PERIOD_h   5

//API BTC price (Update to USDT cus it's more liquidity and flow price updade)   

//#define getBTCAPI "https://api.coindesk.com/v1/bpi/currentprice.json" -- doesn't work anymore
//#define getBTCAPI "https://api.blockchain.com/v3/exchange/tickers/BTC-USDT" -- updates infrequently
#define getBTCAPI "https://api.coingecko.com/api/v3/simple/price?ids=bitcoin&vs_currencies=usd"

#define UPDATE_BTC_min   1

//API Block height
#define getHeightAPI "https://mempool.space/api/blocks/tip/height"
#define UPDATE_Height_min 2

//APIs Global Stats
#define getGlobalHash "https://mempool.space/api/v1/mining/hashrate/3d"
#define getDifficulty "https://mempool.space/api/v1/difficulty-adjustment"
#define getFees "https://mempool.space/api/v1/fees/recommended"
#define UPDATE_Global_min 2

//API public-pool.io
// https://public-pool.io:40557/api/client/btcString
#define getPublicPool "https://public-pool.io:40557/api/client/" // +btcString
#define UPDATE_POOL_min   1

#define NEXT_HALVING_EVENT 1050000 //840000
#define HALVING_BLOCKS 210000

enum NMState {
  NM_waitingConfig,
  NM_Connecting,
  NM_hashing
};

typedef struct{
  uint8_t screen;
  bool rotation;
  NMState NerdStatus;
}monitor_data;

typedef struct{
  String globalHash; //hexahashes
  String currentBlock;
  String difficulty;
  String blocksHalving;
  float progressPercent;
  int remainingBlocks;
  int halfHourFee;
  double difficultyNum; // custom: network difficulty as number
  double hashrateNum;   // custom: network hashrate in H/s
  float adjChangePct;   // custom: estimated next difficulty change (%)
  long adjRemainingBlocks; // custom: blocks to next adjustment
#ifdef NERDMINER_T_HMI
  int fastestFee;
  int hourFee;
  int economyFee;
  int minimumFee;
#endif
}global_data;

typedef struct {
  String completedShares;
  String totalMHashes;
  String totalKHashes;
  String currentHashRate;
  String templates;
  String bestDiff;
  String timeMining;
  String valids;
  String temp;
  String currentTime;
}mining_data;

typedef struct {
  String completedShares;
  String totalKHashes;
  String currentHashRate;
  String btcPrice;
  String blockHeight;
  String currentTime;  
  String currentDate;
}clock_data;

typedef struct {
  String currentHashRate;
  String valids;
  unsigned long currentHours;
  unsigned long currentMinutes;
  unsigned long currentSeconds;
}clock_data_t;

typedef struct {
  String completedShares;
  String totalKHashes;
  String currentHashRate;
  String btcPrice;
  String currentTime;
  String halfHourFee;
#ifdef NERDMINER_T_HMI
  String hourFee;
  String fastestFee;
  String economyFee;
  String minimumFee;
#endif
  String netwrokDifficulty;
  String globalHashRate;
  String blockHeight;
  float progressPercent;
  String remainingBlocks;
}coin_data;

typedef struct{
  int workersCount;       // Workers count, how many nerdminers using your address
  String workersHash;     // Workers Total Hash Rate
  String bestDifficulty;  // Your miners best difficulty
}pool_data;

typedef struct {          // custom "Mi minero" screen
  String btcPrice;
  String currentHashRate;
  String bestToday;
  String bestAll;
  String distance;        // network difficulty / best share ever
  String currentTime;
  String timeMining;
}my_data;

// custom "Mempool" screen (mempool.space style)
#define MEMPOOL_BLOCKS_SHOWN 3
#define getMempoolBlocksAPI "https://mempool.space/api/v1/fees/mempool-blocks"
#define getRecentBlocksAPI  "https://mempool.space/api/v1/blocks"
#define getRecommendedFeesAPI "https://mempool.space/api/v1/fees/recommended"
#define UPDATE_MEMPOOL_sec 60

typedef struct {
  float medianFee;   // sat/vB
  float feeLow;
  float feeHigh;
  int nTx;
}pending_block;

typedef struct {
  long height;
  float medianFee;
  int txCount;
  unsigned long timestamp; // unix UTC
}mined_block;

typedef struct {
  pending_block pending[MEMPOOL_BLOCKS_SHOWN]; // [0] = next block
  mined_block mined[MEMPOOL_BLOCKS_SHOWN];     // [0] = latest block
  int nPending;
  int nMined;
  int totalPendingBlocks;  // how many projected blocks mempool.space returns
  float feeEconomy, feeLow, feeMedium, feeHigh;
  String btcPrice;
  String netHashrate, myHashrate;   // bottom panels
  String netDifficulty, bestShare;
  unsigned long nowUtc;    // 0 if NTP not synced
  String currentTime;
}mempool_data;

// custom "Tu vs la red" screen
typedef struct {
  String netHashrate;     // e.g. "982 EH/s"
  String myHashrate;      // e.g. "245 KH/s"
  String shareOfNet;      // e.g. "1 : 4.0e15"
  String netDifficulty;   // e.g. "148.2T"
  String poolDifficulty;  // difficulty your pool asks you for
  String bestShare;       // all-time best share
  String probDay;         // probability of finding a block today
  String expectedTime;    // expected time to a block, vs age of universe
  String nextAdjustment;  // e.g. "+1.2% en 812 blq"
  String blockReward;     // e.g. "3.125 BTC $285k"
  String btcPrice;
  String currentTime;
}vsnet_data;

// custom "Pools" screen (mempool.space /mining)
#define POOLS_TOP 8
typedef struct { char name[16]; int blocks; } pool_entry;
typedef struct {
  pool_entry top[POOLS_TOP];
  int nTop;
  int otherBlocks;
  int totalBlocks;
  double hashrate1w;      // H/s, estimated over 1 week
  String btcPrice, currentTime;
}pools_data;

// custom "Hashrate y dificultad" screen
#define HR_MAX_POINTS 370
#define DIFF_MAX_POINTS 40
typedef struct {
  float *hashrate;        // EH/s per day (points to static buffer)
  int nHashrate;
  uint32_t tsFirst, tsLast;
  float *diff;            // T, per adjustment
  uint32_t *diffTime;
  int nDiff;
  double hashrate1w;      // H/s
  double difficulty;      // current
  String btcPrice, currentTime;
}hashchart_data;

// custom "Lightning" screen
#define LN_COUNTRIES 40
typedef struct { char iso[3]; int count; } ln_country;
typedef struct {
  double capacityBTC;
  long nodes, channels;
  int avgFeeRate, avgBaseFee;   // ppm, msat
  ln_country countries[LN_COUNTRIES];
  int nCountries;
  String btcPrice, currentTime;
}lightning_data;

pools_data getPoolsData(void);
hashchart_data getHashChartData(void);
lightning_data getLightningData(void);

void setup_monitor(void);
vsnet_data getVsNetData(unsigned long mElapsed);
my_data getMyData(unsigned long mElapsed);
mempool_data getMempoolData(unsigned long mElapsed);

mining_data getMiningData(unsigned long mElapsed);
clock_data getClockData(unsigned long mElapsed);
coin_data getCoinData(unsigned long mElapsed);
pool_data getPoolData(void);

clock_data_t getClockData_t(unsigned long mElapsed);
String getPoolAPIUrl(void);

#endif //MONITOR_API_H
