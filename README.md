# Context-Aware Tournament Branch Predictor

This branch predictor selects between global gshare and a local-history
predictor. Its chooser folds the branch address
and XORs it with the ten most recent global branch outcomes. The design
reuses the existing global history register and adds no hardware state for
the chooser context.

## Design

| Component | Index or state | Logical storage |
| --- | --- | ---: |
| Global gshare | PC XOR 16-bit global history | 16 KiB |
| Local predictor | PC XOR 15-bit local history | 8 KiB |
| Local history table | Folded PC | 3.75 KiB |
| Chooser | Folded PC XOR the low 10 bits of global history | 4 KiB |
| Global history register | 16 recent conditional branch outcomes | 16 bits |
| **Total** | | **260,112 bits** |

The folded PC is `PC ^ (PC >> 16)`. Both component predictors learn from the
resolved outcome. The chooser trains toward the correct component when the
two predictions disagree. The hardware budget is 32 KiB, leaving 254 bytes
unused.

## Evaluation

The simulator toolkit's default suite contains 22 traces (12 short and 10 long).
Each trace has equal weight in the arithmetic mean. MPKI counts conditional
branch mispredictions per 1,000 instructions.

| Predictor | AMEAN MPKI |
| --- | ---: |
| 17-bit gshare baseline | 6.10786 |
| Reference tournament, PC-only chooser | 5.45827 |
| **Final tournament, 10-bit chooser context** | **5.32664** |

The final design lowered AMEAN MPKI by **12.79%** relative to gshare and
**2.41%** relative to the reference tournament. Ten bits had the lowest mean
among the six tested lengths (0, 2, 4, 6, 8, and 10 bits). From 8 to 10 bits,
the gain fell to 0.01882 MPKI as training spread across more entries and
conflicting updates increased.

The [context-length sweep](results/chooser-history-sweep.csv) records per-trace
MPKI, instruction and misprediction counts, and chooser diagnostics.

## Build and run

Use the simulator toolkit and trace files provided for the benchmark. The
kit supplies the simulator entry point, headers, Makefile, and scripts. From
the root of this repository, set `KIT` to the path of your extracted kit.

```sh
KIT="/absolute/path/to/branch-predictor-kit"
cp predictor.cc predictor.h "$KIT/sim/"
make -C "$KIT/sim"
(cd "$KIT/sim" && ./predictor ../traces/SHORT-INT-1.cbp4.gz)
```

To run and summarize the toolkit's default suite:

```sh
(cd "$KIT/scripts" && perl -I. runall.pl -d ../results/context10)
# Wait for all 22 result files to contain their final MPKI before summarizing.
(cd "$KIT/scripts" && perl -I. getdata.pl -d ../results/context10)
```
