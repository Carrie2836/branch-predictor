#include "predictor.h"
#include <algorithm>

namespace {

void Train(uint8_t& counter, bool taken) {
  if (taken) {
    if (counter < 3) ++counter;
  } else if (counter > 0) {
    --counter;
  }
}

}  // namespace

PREDICTOR::PREDICTOR() : globalHistory(0) {
  std::fill_n(globalTable, globalMask + 1, 2);
  std::fill_n(localHistories, historyMask + 1, 0);
  std::fill_n(localTable, localMask + 1, 2);
  std::fill_n(chooser, chooserMask + 1, 0);
}

bool PREDICTOR::GetPrediction(UINT32 PC) {
  const uint32_t globalIndex = (PC ^ globalHistory) & globalMask;
  const uint32_t foldedPC = PC ^ (PC >> 16);
  const uint32_t historyIndex = foldedPC & historyMask;
  const uint32_t localIndex = (PC ^ localHistories[historyIndex]) & localMask;
  const uint32_t chooserIndex =
      (foldedPC ^ (globalHistory & chooserHistoryMask)) & chooserMask;
  const uint8_t counter =
      chooser[chooserIndex] < 2 ? globalTable[globalIndex] : localTable[localIndex];
  return counter >= 2;
}

void PREDICTOR::UpdatePredictor(UINT32 PC, bool resolveDir, bool, UINT32) {
  const uint32_t globalIndex = (PC ^ globalHistory) & globalMask;
  const uint32_t foldedPC = PC ^ (PC >> 16);
  const uint32_t historyIndex = foldedPC & historyMask;
  const uint32_t localIndex = (PC ^ localHistories[historyIndex]) & localMask;
  const uint32_t chooserIndex =
      (foldedPC ^ (globalHistory & chooserHistoryMask)) & chooserMask;
  // Train the chooser from the predictions made before any state changed.
  const bool globalPrediction = globalTable[globalIndex] >= 2;
  const bool localPrediction = localTable[localIndex] >= 2;
  if (globalPrediction != localPrediction) {
    Train(chooser[chooserIndex], localPrediction == resolveDir);
  }
  Train(localTable[localIndex], resolveDir);
  Train(globalTable[globalIndex], resolveDir);
  localHistories[historyIndex] =
      ((localHistories[historyIndex] << 1) | resolveDir) & localMask;
  globalHistory = ((globalHistory << 1) | resolveDir) & globalMask;
}
