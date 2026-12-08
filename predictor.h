#ifndef BRANCH_PREDICTOR_H
#define BRANCH_PREDICTOR_H

#include "tracer.h"
#include <stdint.h>

class PREDICTOR {
 public:
  PREDICTOR();
  bool GetPrediction(UINT32 PC);
  void UpdatePredictor(UINT32 PC, bool resolveDir, bool predDir, UINT32 branchTarget);
  void TrackOtherInst(UINT32, OpType, UINT32) {}

 private:
  static const uint32_t globalMask = (1u << 16) - 1;
  static const uint32_t localMask = (1u << 15) - 1;
  static const uint32_t historyMask = (1u << 11) - 1;
  static const uint32_t chooserMask = (1u << 14) - 1;
  // Reuse the ten most recent outcomes from the 16-bit global history.
  static const uint32_t chooserHistoryMask = (1u << 10) - 1;

  // Each counter models two hardware bits. Each local history uses 15 bits.
  // Together the tables and global history model 31.75 KiB + 16 bits.
  uint16_t globalHistory;
  uint8_t globalTable[globalMask + 1];
  uint16_t localHistories[historyMask + 1];
  uint8_t localTable[localMask + 1];
  uint8_t chooser[chooserMask + 1];
};

#endif
