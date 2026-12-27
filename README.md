CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 125 complete; local and hosted verification passed)

- C++ Projects 1–125 are complete in strict sequence. C++ Project 126 is next and has not started. Python Projects 1–1000 begin only after C++ Project 1000.
- Project 125 — ByteWindowErrorRunMagnitudeSnScale implements the Sn robust scale estimator over mean absolute magnitudes from maximal consecutive negative/zero/positive residual-sign runs. For each run magnitude x_i it computes median_j(|x_i-x_j|), then the median of those inner medians, applying the 1.1926 asymptotic normal-consistency factor. This is distinct from Project 122 MAD, Project 123 Qn, and Project 124 Tukey biweight midvariance. Finite-sample correction is intentionally omitted.
- Project 125 includes reusable C++20 API and implementation, deterministic demonstration, CMake/CTest, 19 always-active regression checks, architecture, beginner-to-advanced explanation, complexity and limitations, click-by-click Linux/macOS/Windows run guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-27: GNU C++ 14.2.0 Release configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest passed 1/1 and direct regression executable reported 19 checks passed. Demo output: observations=9, runs=4, raw_sn=1.125000, normal_consistent_sn=1.341675.
- Hosted verification: corrected GitHub Actions run #4 (ID 52115475681; head commit b4c02135336f8dbfdfff1534a538e9c2517feab2) completed successfully on 2026-12-27. Inspected job build-test-demo: checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all succeeded. Initial run #1 (52115340032) passed build/tests but failed the demonstration because of shell splitting on the project directory's space; workflow correction was committed in 28f589fbe2abe3b1105604d821afb2d6b7135758 and the corrected run succeeded.
- Project 125 is complete. Project 126 has not started. No future placeholder directories were created.

---

CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 125 active; local verification passed, hosted verification pending)

- C++ Projects 1–124 are complete in strict sequence. C++ Project 125 — ByteWindowErrorRunMagnitudeSnScale is active. Project 126 has not started. Python Projects 1–1000 begin only after C++ Project 1000.
- Project 125 implements the Sn robust scale estimator over mean absolute magnitudes of maximal consecutive negative/zero/positive residual-sign runs. For each run magnitude x_i it computes median_j(|x_i-x_j|), then the median of those inner medians, with asymptotic normal consistency factor 1.1926. This is distinct from Project 122 MAD, Project 123 Qn, and Project 124 Tukey biweight midvariance. Finite-sample correction is intentionally omitted.
- Project 125 includes a reusable C++20 API, implementation, deterministic demo, CMake/CTest, 19 always-active regression checks, architecture, beginner-to-advanced explanation, complexity/limitations, click-by-click Linux/macOS/Windows run guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-27: GNU C++ 14.2.0 Release configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest passed 1/1 and direct regression executable reported 19 checks passed. Demo output: observations=9, runs=4, raw_sn=1.125000, normal_consistent_sn=1.341675. An initial incorrect expected scaled value was corrected from 1.343175 to the computed 1.341675 before the successful full rerun.
- Hosted verification attempt 52115340032 on 2026-12-27 passed checkout, Release configuration, strict-warning build, and CTest, but the demonstration step failed because the shell split the unquoted path `./cpp/project 125/build/sn_scale_demo`. Corrected the workflow in commit 28f589fbe2abe3b1105604d821afb2d6b7135758 to change into the quoted project directory before running the executable. A corrected hosted rerun, #4 (ID 52115475681, head commit b4c02135336f8dbfdfff1534a538e9c2517feab2), was queued and is currently in progress; checkout succeeded and Release configuration is running. A successful rerun is still required before Project 125 can be marked complete. Project 126 has not started. No future placeholder directories were created.

---

CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 124 complete; local and hosted verification passed)

- C++ Projects 1–124 are complete in strict sequence. C++ Project 125 is next and has not started. Python Projects 1–1000 begin only after C++ Project 1000.
- Project 124 — ByteWindowErrorRunMagnitudeBiweightScale implements Tukey's biweight midvariance over mean absolute magnitudes of maximal consecutive negative/zero/positive residual-sign runs. It includes a reusable C++20 API, implementation, deterministic demo, CMake/CTest, 14 always-active regression checks, architecture, beginner-to-advanced explanation, complexity/limitations, click-by-click Linux/macOS/Windows run guide, and a dedicated GitHub Actions workflow.
- Fresh local verification on 2026-12-27 used the exact committed source files fetched from this branch: GNU C++ 14.2.0, CMake Release, -Wall -Wextra -Wpedantic -Werror; configure/build succeeded, CTest passed 1/1, the direct test executable reported 14 checks passed, and the demo printed observations=9, runs=4, median_magnitude=2.500, mad=0.750, biweight_scale=1.735.
- Hosted GitHub Actions run 52100688571 (head commit 0f65f4a608a85ca93e085aac8ce0a0025766a2ac) completed successfully on 2026-12-27. Inspected job steps confirmed checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all succeeded.
- Project 124 is complete. Project 125 has not started. No future placeholder directories were created.

---

CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 123 complete; local and hosted verification passed)

- C++ Projects 1–123 are complete in strict sequence. C++ Project 124 is next and has not started. Python Projects 1–1000 begin only after C++ Project 1000.
- Project 123 — ByteWindowErrorRunMagnitudeQnScale is a distinct Qn robust scale estimator, replacing an earlier MAD draft that duplicated Project 122. It groups integer residuals into maximal consecutive negative/zero/positive sign runs, computes each run's mean absolute magnitude, forms all pairwise absolute distances between run magnitudes, selects the Qn order statistic at one-based rank k = choose(floor(r/2)+1, 2), and applies the asymptotic Gaussian consistency factor 2.2219. Finite-sample correction is intentionally omitted and documented.
- Project 123 includes a reusable C++20 API, implementation, demonstration, CMake/CTest, 18 always-active regression assertions, architecture/working structure, beginner-to-advanced statistical explanation, complexity and limitations, click-by-click Linux/macOS/Windows run guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-27: a fresh Git clone was attempted but this execution environment could not resolve github.com. To avoid claiming an unavailable clone, the exact committed header, implementation, demo, tests, and CMake files were fetched through the connected GitHub integration and reconstructed in an isolated local workspace. GNU C++ 14.2.0 Release configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest passed 1/1, direct regression executable reported 18 checks passed, and demo output was observations=9, runs=4, pairwise_distances=6, order_statistic_rank=3, raw_qn=1.500, robust_scale=3.333.
- Hosted verification: Project123-QnScale run #9 (ID 52087952160, associated with workflow correction commit 2bfcf180577fcff31fa37705e27f55e6086eb843) and run #10 (ID 52087970806, triggered by the subsequent documentation commit) both completed successfully on 2026-12-27. The inspected run #10 job reported successful checkout, Release configuration, strict-warning compilation, regression tests, demonstration, and job completion. The final Qn CMake/workflow snapshot was therefore verified in hosted CI.
- Project 123 is complete. Project 124 has not started. No future placeholder directories were created; prior MAD draft history remains in Git history, while the active project tree contains the Qn implementation.

---



CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 122 complete; local and hosted verification passed)

- Hosted verification: first run #1 (ID 52068064649) built and passed CTest but exposed an unquoted executable path containing a space in the demonstration step. Fixed the workflow in commit d69f8a67d34da5d32613b690cf1752963570e616. Rerun #2 (ID 52073989110, head commit d69f8a67d34da5d32613b690cf1752963570e616) completed successfully on 2026-12-27: checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed; the actual run and job step summaries were inspected.

- C++ Projects 1–122 are complete in strict sequence. C++ Project 123 is next and has not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 122 extracts maximal consecutive negative/zero/positive residual-sign runs, computes each run's mean absolute magnitude, and estimates robust scale using the median absolute deviation (MAD), with a 1.482602218505602 normal-consistency factor. It includes a reusable C++20 API, demonstration, CMake/CTest, 23 always-active regression assertions, architecture, beginner-to-advanced explanation, complexity/limitations, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-27: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest passed 1/1, direct regression executable reported 23 checks passed, and demonstration printed observations=9, runs=4, median_magnitude=2.500, MAD=0.750, normal_consistent_scale=1.112. Initial test fixtures exposed two incorrect assumptions (same-sign residuals form one run); fixtures were corrected and the complete suite rerun successfully.
- Project 122 is complete after successful hosted rerun #2. Project 123 has not started. No future placeholder directories were created.

---

CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 121 complete; local and hosted verification passed)

- C++ Projects 1–121 are complete in strict sequence. C++ Project 122 is next and has not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 121 — ByteWindowErrorRunMagnitudeHuberMean groups integer residuals into maximal consecutive negative/zero/positive sign runs, computes each run's mean absolute magnitude, and estimates a robust central magnitude using the Huber M-estimator. The location solves sum(clamp(x_i - mu, -delta, delta)) = 0 by deterministic bisection. The reusable C++20 API validates finite positive delta, handles empty input and INT_MIN safely, and returns run boundaries, run means, arithmetic comparison mean, Huber estimate, and iteration count. Documentation includes architecture, beginner-to-advanced explanation, complexity/limitations, regression coverage, and click-by-click Windows/macOS/Linux build/run instructions.
- Local verification record (2026-12-27): GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest passed 1/1 and direct regression executable reported 24 checks passed. Demonstration values: observations=9, runs=4, delta=1.500, arithmetic_mean=3.125, huber_mean=2.667, iterations=128. These local results were recorded in the project checkpoint before hosted completion.
- Hosted verification: dedicated GitHub Actions run #2 (ID 52055686211, corrected source commit 308c4a7cb5ca6bb811766a79989dfeb22f862646) completed successfully on 2026-12-27. Checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed; the actual job and step summaries were inspected during this run.
- Project 121 is complete. Project 122 has not started. No future placeholder directories were created.

---


CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 120 complete; local and hosted verification passed)

- C++ Projects 1–120 are complete in strict sequence. C++ Project 121 is next and has not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 120 — ByteWindowErrorRunMagnitudeTrimmedMean extracts maximal consecutive negative/zero/positive residual-sign runs, computes each run's mean absolute magnitude, and calculates a configurable symmetric trimmed mean by excluding k smallest and k largest run means from the aggregate. Original run records and original-order retained/trimmed indices are preserved. It includes a reusable C++20 API, demo, CMake/CTest, 26 always-active regression assertions, architecture, beginner-to-advanced explanation, complexity and limitations, click-by-click Windows/macOS/Linux guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-27: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest passed 1/1, direct regression executable reported 26 checks passed, and demonstration printed observations=9, runs=4, trim_each_tail=1, original_mean=3.125, trimmed_mean=2.500, trimmed_run_indices=0,2. The first test run found an incorrect tie-case expectation; it was corrected for deterministic original-index tie-breaking and the full suite was rerun successfully.
- Hosted verification: dedicated GitHub Actions run #1 (ID 52050060309, source commit e947cf5255c9e0fcae39a0243494b994439a9abb) completed successfully on 2026-12-27. Checkout, Release configuration, strict-warning build, regression tests, demonstration and job completion all passed; job and step summaries were inspected.
- Project 120 is complete. Project 121 has not started. No future placeholder directories were created.

CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 120 active; local verification passed, hosted verification pending)

- C++ Projects 1–119 are complete in strict sequence. C++ Project 120 — ByteWindowErrorRunMagnitudeTrimmedMean is active. Project 121 has not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 120 extracts maximal consecutive negative/zero/positive residual-sign runs, computes each run's mean absolute magnitude, and calculates a configurable symmetric trimmed mean by excluding k smallest and k largest run means from the aggregate. Original run records and original-order retained/trimmed indices are preserved. It includes a reusable C++20 API, demo, CMake/CTest, 26 always-active regression assertions, architecture, beginner-to-advanced explanation, complexity and limitations, click-by-click Windows/macOS/Linux guide, and a dedicated GitHub Actions workflow.
- Local verification on 2026-12-27: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest passed 1/1, direct regression executable reported 26 checks passed, and demonstration printed observations=9, runs=4, trim_each_tail=1, original_mean=3.125, trimmed_mean=2.500, trimmed_run_indices=0,2. An initial tie-case expectation was corrected to match deterministic original-index tie-breaking, then the complete suite was rerun successfully.
- Hosted verification has been triggered by the project commit and is pending. Project 120 remains active until the dedicated workflow succeeds and is inspected. Project 121 has not started. No future placeholder directories were created.

CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 119 complete; local and hosted verification passed)

- C++ Projects 1–119 are complete in strict sequence. C++ Project 120 is next and has not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 119 — ByteWindowErrorRunMagnitudeWinsorization groups residuals into maximal consecutive negative/zero/positive sign runs, computes each run's mean absolute magnitude, derives nearest-rank Q1/Q3 and Tukey 1.5×IQR fences, and clamps only derived run means outside the fences. Original residuals, run boundaries, original means, adjusted means, and per-run clamp flags are retained. It includes a reusable C++20 API, deterministic demonstration, CMake/CTest, 24 always-active regression assertions, architecture, beginner-to-advanced explanation, complexity and statistical limitations, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow.
- Local verification record (2026-12-27): GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest passed 1/1 and all 24 direct regression assertions passed. The initial compile caught an invalid zero-length std::array fixture; it was corrected to an empty std::span before the successful full rerun. Demonstration values: observations=9, runs=4, Q1=1.500, Q3=3.000, fences=-0.750/5.250, original_mean=3.125, winsorized_mean=2.9375, one upper-clamped run.
- Hosted verification: dedicated GitHub Actions run #1 (ID 52037092096, head commit a99f28cbac3f78b8cc26e0de66052a2cf2046e59) completed successfully on 2026-12-27. Checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed. The run's job and step summaries were inspected directly.
- Project 119 is complete. Project 120 has not started. No future placeholder directories were created.

CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 118 complete; local and hosted verification passed)

- C++ Projects 1–118 are complete in strict sequence. C++ Project 119 is next and has not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 118 — ByteWindowErrorRunMagnitudeOutliers detects outlier mean absolute residual magnitudes across maximal consecutive negative/zero/positive sign runs using Tukey's 1.5×IQR fences. It includes a reusable C++20 API, per-run start/length/mean details, nearest-rank Q1/Q3, IQR, lower/upper fences, original-order outlier run indices, deterministic demo, CMake/CTest, 28 always-active regression assertions, architecture, beginner-to-advanced explanation, complexity/limitations, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-27: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded in an isolated workspace reconstructed from the committed source and regression test content. CTest passed 1/1; all 28 assertions passed; demonstration reported observations=9, runs=4, q1=1.500, q3=3.000, iqr=1.500, lower_fence=-0.750, upper_fence=5.250, outlier_runs=2.
- Hosted verification: dedicated Project 118 GitHub Actions run #1 (ID 52030678607, head commit d7463f58fb9febe75627288e4813dfbc710e0ebb) completed successfully on 2026-12-27. Checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed.
- Project 118 is complete; Project 119 has not started. The project files and this tracker were committed incrementally to development/project-series. No future placeholder directories were created.

CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 116 complete)

- C++ Projects 1–116 are complete in strict sequence. C++ Project 117 is next; Projects 118–1000 have not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 116 — ByteWindowErrorRunMagnitudeProfile provides a C++20 API that partitions residuals into maximal negative/zero/positive sign runs and reports each run's start index, length, total and mean absolute magnitude, and peak absolute residual. The aggregate profile reports observation/run counts, total magnitude, mean of per-run mean magnitudes, and minimum/maximum per-run mean magnitude. It includes implementation, demo, CMake/CTest, 24 regression assertions, architecture, beginner-to-advanced explanation, complexity/limitations, click-by-click Windows/macOS/Linux run guide, and a dedicated GitHub Actions workflow.
- Source verification caught and fixed an aggregation defect: the implementation had summed per-run means without dividing by the number of runs. The fix computes the arithmetic mean correctly; the documented sample reports 3.125. The regression assertion for this value failed before the fix and passed afterward.
- Local verification on 2026-12-27: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded in an isolated workspace reconstructed from the fetched repository sources; CTest passed 1/1, all 24 regression assertions passed, and the demonstration reported observations=9, runs=4, total_absolute_magnitude=31.000, mean_run_magnitude=3.125, minimum=1.500, maximum=6.000.
- Hosted verification: Project 116 GitHub Actions run #4 (ID 52010897522, head commit abbe850fefa2bd1dba251b0ab813467225ce5fde) completed successfully on 2026-12-27. Checkout, Release configuration, strict-warning compilation, regression tests, demonstration, and job completion all passed. The fix was committed as abbe850fefa2bd1dba251b0ab813467225ce5fde.
- Project 116 is complete; Project 117 has not started. No future placeholder directories were created.
CURRENT ROADMAP CHECKPOINT — 2026-12-27 (Project 115 complete)

- C++ Projects 1–115 are complete in strict sequence. C++ Project 116 is next; Projects 117–1000 have not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 115 measures Pearson correlation across maximal residual-sign runs between each run's length and its mean absolute residual magnitude. It includes a reusable C++20 API, implementation, demo, CMake/CTest, 18 always-active regression assertions, architecture, beginner-to-advanced explanation, complexity and limitations, click-by-click Windows/macOS/Linux run guide, and a dedicated GitHub Actions workflow.
- Local verification on 2026-12-27: GNU C++ 14.2.0 Release configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest 1/1 passed, all 18 assertions passed, and the demo printed observations=9, runs=4, defined=true, run_length_mean_magnitude_correlation=0.950933. The initial test runs exposed incorrect expected values and a constant-run-length fixture; those fixtures were corrected before the successful clean build/test run.
- Project 115 source, tests, documentation, CMake, demo, and workflow have been committed individually to development/project-series. Hosted verification: GitHub Actions run #1 (ID 51996103367, workflow ByteWindowErrorRunMagnitudeCorrelation, source commit bd5cf5deab9da399a129dd0d7bd6dc438fc2b247) completed successfully on 2026-12-26. Checkout, Release configuration, strict-warning build, CTest 1/1, demonstration, and job completion all passed; the hosted demo matched correlation=0.950933. Project 116 has not started and no future placeholder directories were created.

CURRENT ROADMAP CHECKPOINT — 2026-12-26 (Project 114 complete)

- C++ Projects 1–114 are complete in strict sequence. C++ Project 115 is next; Projects 116–1000 have not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 114 — ByteWindowErrorRunAutocorrelation extracts maximal consecutive negative/zero/positive residual-sign run lengths and computes lagged Pearson correlation between aligned run-length slices. It includes a reusable C++20 API, explicit defined/undefined result state, demo, CMake/CTest, 20 always-active regression assertions, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-26: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest 1/1 passed and all 20 assertions passed. The demo printed observations=11, runs=6, lag=1, defined=true, correlation=-0.428571. The test executable was also run directly and printed "20 checks passed".
- Hosted verification: GitHub Actions run #1 (ID 51981638450, workflow ByteWindowErrorRunAutocorrelation) completed successfully on 2026-12-26. The build-test job's checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion steps all reported success. No Project 115 or future placeholder directories were created.

# C++ & Python Advanced Project Lab

A structured roadmap of 2,000 practical software projects: 1,000 in C++ followed by 1,000 in Python. Each project is developed sequentially and includes working source, tests, a summary, architecture notes, beginner-to-advanced explanation, and a step-by-step run guide.

HISTORICAL ROADMAP CHECKPOINT — 2026-12-26 (Project 113 complete; superseded by Project 114 completion above)

- C++ Projects 1–113 are complete in strict sequence. C++ Project 114 is next and has not started; Projects 115–1000 have not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 113 — ByteWindowErrorRunEntropy measures Shannon entropy of maximal consecutive residual-sign run lengths. It provides a reusable C++20 API, run-length histogram, entropy in bits, normalized entropy, demo, CMake/CTest, 34 always-active regression assertions, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux guide, and dedicated GitHub Actions workflow. Local GNU C++ 14.2.0 Release configure/build with -Wall -Wextra -Wpedantic -Werror succeeded on 2026-12-26; CTest 1/1 passed, all 34 assertions passed, and demo output matched H=1.521928 bits and normalized entropy=0.960230. Hosted GitHub Actions run #1 (ID 51974566427, head commit 6fc32ba8f03a4396b2f6e3a38c5a630b4b8a31fb) succeeded on 2026-12-26; checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion passed. Project 114 has not started; no future placeholder directories were created.
- Project 112 — ByteWindowErrorRunDistribution provides a reusable C++20 residual-sign run-length distribution API: observation/run counts, shortest/longest run, mean/median run length, and run-length frequency histogram. It includes implementation, demo, CMake/CTest, 23 always-active regression assertions, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow.
- Local verification recorded on 2026-12-26: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest 1/1 passed, all 23 assertions passed, and demonstration output matched the documented five runs and run-length histogram.
- Hosted verification: GitHub Actions run #1 (ID 51960758963, head commit f0f7f0988ccfaf01f39370dd3d2320aafb754a1d) completed successfully on 2026-12-26. The build-test job's checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion steps all reported success. Project 113 is active and its dedicated hosted workflow is pending; Project 114 has not started and no future placeholder directories were created.
CURRENT ROADMAP CHECKPOINT — 2026-12-26 (Project 110 complete)

- C++ Projects 1–110 are complete in strict sequence. C++ Project 111 is next and has not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 110 provides a reusable C++20 run-length encoding of consecutive prediction-residual signs (negative, zero, positive), retaining each run's start index, length, and endpoint residuals. It includes public API, implementation, demo, CMake/CTest, 18 always-active regression assertions, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-26: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded after correcting a test-macro syntax issue found by the first compile; CTest 1/1 passed, all 18 assertions passed, and the demo output matched the documented four runs.
- Hosted verification: GitHub Actions run #1 (ID 51940147838, head commit b202210ec125163b0ff7b7fafdbd8ee6a623ea4e) succeeded on 2026-12-26. Checkout, Release configuration, strict-warning build, CTest regression tests, demonstration, and job completion all passed. Project 111 has not started; no future placeholder directories were created.


- C++ Projects 1–109 are complete in strict sequence. C++ Project 110 is next and has not started. Python Projects 1–1000 remain not started and begin only after C++ Project 1000.
- Project 109 — ByteWindowErrorTransitions provides a reusable C++20 3×3 transition matrix for adjacent prediction-residual signs (negative, zero, positive), retaining signed residuals, row totals, transition count, and optional conditional probabilities. It includes public API, implementation, demonstration, CMake, 24 always-active regression assertions, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow.
- Local verification on 2026-12-26: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest 1/1 passed, all 24 regression assertions passed, and the demonstration output matched the documented matrix. An initial test expectation was corrected and the complete suite rerun successfully.
- Hosted verification: GitHub Actions run #1 (ID 51933721507, head commit 499a54e821399efbb140d2dc1a072ac6186c7265) succeeded on 2026-12-26 using GNU C++ 15.2.0. Release configuration, strict-warning compilation, CTest 1/1, demonstration, and job completion all passed. The logs show 100% tests passed and the expected 3×3 transition counts.
- No future placeholder directories were created.

HISTORICAL ROADMAP CHECKPOINT — 2026-12-26 (Project 109 active at an earlier checkpoint; superseded by Project 110 completion above)

- C++ Projects 1–109 are now complete in strict sequence. Project 110 is active; Project 111 has not started. Python Projects 1–1000 remain blocked until C++ Project 1000 is complete.
- Project 109 implements a reusable C++20 3×3 transition matrix for adjacent prediction-residual signs (negative, zero, positive), retaining signed residuals, row totals, transition count, and optional conditional probabilities. It includes API, implementation, demo, CMake, 24 always-active regression assertions, architecture, beginner-to-advanced explanation, click-by-click platform run guide, and a dedicated GitHub Actions workflow.
- Local verification on 2026-12-26: GNU C++ 14.2.0 Release CMake configure/build with -Wall -Wextra -Wpedantic -Werror succeeded; CTest 1/1 passed, all 24 regression assertions passed, and the demonstration output matched the documented transition matrix. One initial test expectation was corrected after the first test run; the complete suite was rerun successfully.
- Project 109 hosted GitHub Actions verification is recorded as successful in the later completion checkpoint above. No future placeholder directories were created.

- C++ Projects 1–107 are complete in strict sequence. Project 107 — ByteWindowErrorOutliers implements Tukey 1.5×IQR residual outlier detection with a reusable C++20 API, fixed 511-bin quartile histogram, demonstration, CMake build, 18 always-active regression assertions, architecture, beginner-to-advanced explanation, and click-by-click Windows/macOS/Linux run guide. Local verification recorded for 2026-12-26: GNU C++ 14.2.0 Release build with `-Wall -Wextra -Wpedantic -Werror`, CTest 1/1, all 18 assertions, and demonstration succeeded. Hosted GitHub Actions run #1 (`51914658581`, head commit `0e2717acb86f1d22b2c563a0e9d135b1f4fe6eb2`) completed successfully on 2026-12-26; the Release configuration, strict-warning build, regression-test step, demonstration step, and job completion all reported success. The demo identified original index 7 with residual +30 as the sole outlier. Project 108 is now complete; Project 109 is now complete; Project 110 is next and has not started. Python Projects 1–1000 have not started. No future placeholder project directories were created.
- C++ Projects 1–108 are complete in strict sequence. Project 108 — ByteWindowErrorMAD computes residual median, median absolute deviation, the 1.4826-scaled robust sigma, and three-sigma robust fences, returning residuals and original outlier indices. It includes a reusable C++20 API, implementation, demo, CMake build, 19 always-active regression assertions, architecture, beginner-to-advanced explanation, and click-by-click run guide. On 2026-12-26 the checked-out branch source was compiled in the isolated Linux workspace with GNU C++ 12.2.0 using `-std=c++20 -Wall -Wextra -Wpedantic -Werror`; all 19 assertions passed and the demo output matched the documented median=0, MAD=0.5, robust_sigma=0.7413, fences ±2.2239, and sole outlier index 7 (residual +30). CMake was unavailable in that workspace, so no local CMake/CTest claim is made. Hosted GitHub Actions run #1 (`51927118652`, head commit `04696428df72eff7ec652b83681856208752ba99`) succeeded on 2026-12-26 using GNU C++ 15.2.0: Release configure, strict-warning build, CTest 1/1, demo, and job completion passed. Project 109 is next and has not started; Python Projects 1–1000 have not started. No future placeholder project directories were created.
- C++ Projects 1–106 are complete in strict sequence. Project 106 — ByteWindowErrorQuantiles provides a C++20 API, fixed 511-bin signed-residual histogram, nearest-rank quantile/median queries, demo, CMake build, 20 always-active regression assertions, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow. Local GNU C++ 14.2.0 Release build with -Wall -Wextra -Wpedantic -Werror succeeded on 2026-12-26; CTest 1/1 passed, all 20 assertions passed, and demo output was q50=2, q90=3, q95=3, q100=3. Hosted GitHub Actions run #1 (ID `51908672099`) succeeded on 2026-12-26: Release configuration, strict-warning build, CTest, demonstration, and job completion passed. At the Project 106 checkpoint, Project 107 was next; it is now complete. Python Projects 1–1000 have not started. No future placeholder project directories were created.
- C++ Projects 1–105 are complete in strict sequence. Project 105 — ByteWindowErrorHistogram provides a C++20 API, implementation, demo, CMake build, 22 always-active regression assertions, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow. Local verification on 2026-12-26: GNU C++ 14.2.0 and CMake 3.31.6 Release configuration/build with `-Wall -Wextra -Wpedantic -Werror`, CTest 1/1, all 22 assertions, and demonstration passed. Hosted GitHub Actions run #2 (ID `51895756758`, head commit `af36bf5e6684aa4fdd9eba720bedd12677d3cd11`) completed successfully on 2026-12-26 using GNU C++ 15.2.0: Release configuration, strict-warning build, CTest 1/1, demonstration, and job completion passed. The demo output was `count=5`, residual -2 frequency 1, -1 frequency 1, +2 frequency 1, and +3 frequency 2. Project 106 has not started; Python Projects 1–1000 have not started. No future placeholder project directories were created.
- Project 100 — ByteWindowKurtosis computes the fourth population central moment and Fisher excess kurtosis for unsigned-byte values in a half-open window. It reuses Project 89's occurrence-position index and Project 94's 256-bin frequency histogram.
- Project 100 includes a reusable C++20 API, implementation, demo, CMake build, 28 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux run guide, and dedicated GitHub Actions workflow.
- Hosted verification: ByteWindowKurtosis GitHub Actions run #1 (ID 51856573447, workflow commit 6e52d8dfb13e30dc84da571f53e778b3f466630e) succeeded on 2026-12-26. GNU C++ 15.2.0 Release configuration and strict-warning build succeeded; CTest 1/1 passed; the demo printed count=4, mean=0.250000, population_variance=0.187500, fourth_central_moment=0.082031, excess_kurtosis=-0.666667. No separate local build/test result is claimed.
- Project 101 — ByteWindowJarqueBera is complete: combines Project 99 population skewness and Project 100 Fisher excess kurtosis into the Jarque–Bera statistic and asymptotic chi-square(2) upper-tail probability. The C++20 API, implementation, demo, CMake build, 21 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click platform run guide, and dedicated CI workflow are committed. Hosted verification: GitHub Actions run #1 `51864060611` succeeded on 2026-12-26; Release configuration, strict-warning compilation, CTest 1/1, demo, and job completion passed. The demo reported count=4, skewness=1.154701, excess_kurtosis=-0.666667, JB=0.962963, and asymptotic p-value approximately 0.6179. No separate local build/test result is claimed. Project 102 is complete; Project 103 is next and has not started. No future placeholder project directories were created.
- Project 102 — ByteWindowCorrelation is complete. Its C++20 public API, two-pass Pearson correlation implementation, demonstration, CMake build, 23 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click Linux/macOS/Windows run guide, and dedicated GitHub Actions workflow are committed. Hosted verification: GitHub Actions run #1 (`51877362384`, workflow commit `d4666e3b90928722f9d39af5f722ad3edc142679`) succeeded on 2026-12-26 using GNU C++ 15.2.0; Release configuration, strict-warning compilation, CTest 1/1, and demo passed. Demo output: `count=5 left_mean=30.000000 right_mean=35.000000 population_covariance=200.000000 pearson_correlation=1.000000`. No separate local build/test result is claimed. Project 103 is complete.

## Progress

### C++

- [x] 1 — PulseSearch
- [x] 2 — TaskForge
- [x] 3 — LogLens
- [x] 4 — TabularForge
- [x] 5 — CacheCraft
- [x] 6 — JsonScope
- [x] 7 — HexaView
- [x] 8 — IniCraft
- [x] 9 — HashTrail
- [x] 10 — DiffCraft
- [x] 11 — ByteCount
- [x] 12 — WordWeaver
- [x] 13 — LineScout
- [x] 14 — DirAtlas
- [x] 15 — TextFlow
- [x] 16 — RadixKit
- [x] 17 — HexCodec
- [x] 18 — CsvPeek
- [x] 19 — CidrCalc
- [x] 20 — GlobScout
- [x] 21 — ByteSketch
- [x] 22 — SemVerKit
- [x] 23 — ExprCraft
- [x] 24 — RangeForge (complete; GitHub Actions run #1 succeeded on 2026-12-21)
- [x] 25 — StreamStats (complete; local and GitHub Actions verification passed 2026-12-21; run #50751081342)
- [x] 26 — PathWeave (complete; corrected NUL-character check; GitHub Actions run #3 succeeded on 2026-12-21; run `50768728064`)
- [x] 27 — DelimCheck (complete; local CTest 1/1 and GitHub Actions run #1 succeeded on 2026-12-21; run `50780086468`)
- [x] 28 — ArgCraft (complete; 15 Release-safe parser regression scenarios; local GNU C++ 14.2.0 CTest 1/1 and CLI checks passed; GitHub Actions run #2 succeeded on 2026-12-21; run `50809369782`)
- [x] 29 — FileStamp (complete; local Release build and CTest 1/1 passed; GitHub Actions run #1 `50820914095` succeeded on 2026-12-21)
- [x] 30 — RunPack (complete; local Release CTest 1/1 and byte-for-byte CLI round trip passed; GitHub Actions run #1 `50845691043` succeeded on 2026-12-21)
- [x] 31 — Base64Kit (complete; local Release build and CTest 1/1 passed; GitHub Actions run #2 `50869083036` succeeded on 2026-12-22 after follow-up regression hardening)
- [x] 32 — UriCodec (complete; 14 regression checks including transactional decode failure behavior; GitHub Actions run #3 `50902173524` succeeded on 2026-12-22; Release configure, strict-warning build, CTest, and CLI round trip passed)
- [x] 33 — DurationKit (complete; C++20 duration parser/formatter, reusable library, CLI, CMake, 11 regression checks, sample, architecture, beginner-to-advanced explanation, and click-by-click run guide committed; local Release build and CTest 1/1 passed after correcting formatter unit order; GitHub Actions run #2 `50934741345` succeeded on 2026-12-22: Release configure, strict-warning build, CTest, and CLI smoke test all passed)
- [x] 34 — TempForge (complete; C++20 CLI, strict numeric/scale validation, absolute-zero enforcement, 15 CLI regression scenarios, architecture and beginner-to-advanced/run documentation; GNU C++ 14.2.0 Release build and CTest 1/1 passed locally; GitHub Actions run #6 `50962870431` succeeded on 2026-12-22)
- [x] 35 — ByteOrder (complete; C++20 endian encoder/decoder, CLI, CMake, 10 always-active regression checks, sample, architecture, beginner-to-advanced explanation, and click-by-click run guide; GitHub Actions run #2 `50971869780` succeeded on 2026-12-22: Release configure, strict-warning build, CTest, big/little-endian CLI checks, and malformed-hex rejection passed)
- [x] 36 — CRC32Kit (complete; C++20 CRC-32/ISO-HDLC library and CLI, CMake, four regression checks, sample, architecture, beginner-to-advanced explanation and click-by-click guide; GNU C++20 strict-warning compile, all four checks and CLI known-vector smoke test passed locally; GitHub Actions run #2 `50989529862` succeeded after the second known-vector regression was committed)
- [x] 37 — Adler32Kit (complete; C++20 Adler-32 library with incremental binary-safe API, CLI, CMake, seven regression scenarios, sample, summary, architecture, beginner-to-advanced explanation, and click-by-click guide; GNU C++ 14.2.0 Release build and CTest 1/1 passed locally; GitHub Actions run #1 `50999870140` succeeded on 2026-12-22 with strict-warning build, CTest, and both CLI known-vector checks)
- [x] 38 — BitCountKit (complete; C++20 bit-counting library and CLI, nine regression scenarios, sample, architecture, beginner-to-advanced explanation, and click-by-click run guide; GitHub Actions run #1 `51009743929` completed successfully on 2026-12-22: Release configure, strict-warning build, CTest, population-count CLI, and maximum-uint64 CLI checks passed)
- [x] 39 — BitFieldKit (complete; C++20 bit-field extraction/insertion library and CLI, 10 regression checks, sample, architecture, beginner-to-advanced explanation, and run guide; corrected neighbor-preservation expectation to `0xff0f`; fetched source rebuilt locally with GNU C++ 14.2.0 Release and CTest 1/1 passed; GitHub Actions run #6 `51044380400` succeeded on 2026-12-22: Release configuration, strict-warning build, CTest, extraction/insertion CLI, full-width extraction, invalid-range rejection, and oversized-field rejection all passed)
- [x] 40 — BitRun (complete; C++20 64-bit bit-run analyzer with reusable library, CLI, CMake, six regression scenarios covering leading-zero runs and 64-bit boundaries, project summary, architecture, beginner-to-advanced explanation, and click-by-click run guide; initial CI failure traced to incorrect expected leading-zero run values and corrected in `269d1b5719c34c074910e2dc30f0a73f023ab3c8`; GitHub Actions run #8 `51055444358` succeeded on 2026-12-22: Release configure, strict-warning build, CTest, known-example CLI, and invalid-input exit-code checks all passed)
- [x] 41 — BitRotateKit (complete; C++20 rotate-left/right, bit reversal, byte swap, CLI, CMake, 12 always-active regression checks, architecture, beginner-to-advanced explanation, and click-by-click run guide; GitHub Actions run #1 `51081179280` succeeded on 2026-12-22: Release configure, strict-warning build, CTest, rotation/reversal CLI checks, and invalid-input rejection passed)
- [x] 42 — BitParity (complete; C++20 parity library and CLI, 10 regression checks, architecture, beginner-to-advanced explanation, and click-by-click run guide; strict-warning local compile and all 10 checks passed; CLI odd/even and invalid-input checks passed; GitHub Actions run #1 `51094212722` succeeded on 2026-12-22)
- [x] 43 — BitFlagKit (complete; C++20 set/clear/toggle/test library and CLI, 14 always-active regression checks, summary/architecture/learning/run documentation; GNU C++ 14.2.0 Release build and CTest 1/1 passed locally with CLI and invalid-input checks; GitHub Actions run #3 `51122712086` succeeded on 2026-12-22 with strict-warning build, CTest, all four operation checks, and invalid-input rejection)
- [x] 44 — BitScanKit (complete; C++20 bit scanning library/CLI, 12 regression checks, summary/architecture/learning/run documentation; GNU C++ 14.2.0 Release build and CTest 1/1 passed locally with CLI checks; GitHub Actions run #1 `51123033408` succeeded on 2026-12-22 with strict-warning build, CTest, bit-scan CLI and invalid-input checks)
- [x] 45 — AlignKit (complete; C++20 checked power-of-two alignment library/CLI, CMake, 13 regression checks, architecture and beginner-to-advanced/run documentation; GitHub Actions runs #2 `51134681030` and #3 `51134789367` both succeeded on 2026-12-22: Release configuration, strict-warning build, CTest, align-up/down/check CLI examples, overflow rejection, invalid-alignment rejection, and final job cleanup all passed; no separate local run claimed)
- [x] 46 — BitWindow (complete; dependency-free C++20 64-bit mask library/CLI, CMake, 14 always-active regression checks, summary, architecture, beginner-to-advanced explanation, and click-by-click run guide; GitHub Actions run #1 `51159850824` succeeded on 2026-12-22: Release configuration, strict-warning build, CTest, low/range/highest-bit CLI checks, invalid-range rejection, and final job cleanup passed)
- [x] 47 — BitHamming (complete; C++20 Hamming-distance library/CLI, nine regression checks, summary, architecture, beginner-to-advanced explanation, and click-by-click run guide; GNU C++ 14.2.0 Release build and CTest 1/1 passed locally on 2026-12-23; GitHub Actions run #1 `51185420370` succeeded with strict-warning build, CTest, known/max-distance CLI, and invalid-input rejection)
- [x] 48 — BitBounds (complete; dependency-free C++20 power-of-two classification/floor/ceiling library and CLI, CMake, 13 always-active regression checks, architecture, beginner-to-advanced explanation, and click-by-click run guide; GitHub Actions run #1 `51196140642` succeeded on 2026-12-23: Release configure, strict-warning build, CTest, CLI smoke tests, and final job cleanup passed; no separate local run claimed)
- [x] 49 — BitRank (complete; C++20 rank/select library and CLI, CMake, ten always-active regression checks, architecture, beginner-to-advanced explanation, and click-by-click run guide; GNU C++ 14.2.0 Release build and CTest 1/1 passed locally; rank/select CLI smoke checks passed; GitHub Actions run #1 `51218329971` succeeded on 2026-12-23)
- [x] 50 — BitGap (complete; dependency-free C++20 binary-gap library/CLI, ten always-active regression checks, architecture, beginner-to-advanced explanation, and click-by-click run guide; GitHub Actions run #1 `51227509831` succeeded on 2026-12-23: Release configure, strict-warning build, CTest, three CLI examples, and invalid-input rejection passed; no separate local run claimed)
- [x] 51 — BitReverse (complete; dependency-free C++20 64-bit bit-reversal library/CLI, CMake, eight always-active regression checks, architecture, beginner-to-advanced explanation, and click-by-click run guide; fetched branch source built locally with GNU C++ 14.2.0 Release and strict warnings, CTest 1/1 passed, three CLI examples passed, negative/overflow inputs rejected with exit 2; GitHub Actions run #1 `51245345892` succeeded on 2026-12-23)
- [x] 52 — BitMirror (complete; local GNU C++ 14.2.0 Release build and CTest 1/1 passed with 10 regression checks; CLI examples passed; GitHub Actions run #1 `51264860238` succeeded on 2026-12-23: Release configure, strict-warning build, regression tests, and CLI checks passed)
- [x] 53 — VarIntKit (complete; unsigned LEB128 C++20 library/CLI, 13 regression scenarios, canonical/overflow validation, CMake, architecture, beginner-to-advanced explanation, and click-by-click run guide; GitHub Actions run #3 `51285087973` succeeded on 2026-12-23: Release configuration, strict-warning build, CTest, encode/decode CLI checks, and malformed-input rejection passed; no separate local run claimed)
- [x] 54 — BitStreamKit (complete; C++20 MSB-first fixed-width bit-stream writer/reader, demo CLI, CMake, 14 regression checks, architecture, beginner-to-advanced explanation, and click-by-click run guide; GitHub Actions run #4 `51308898172` succeeded on 2026-12-23: Release configuration, strict-warning build, CTest 1/1, and demo output `bits=13 bytes=BD 28` verified)
- [x] 55 — BitVectorKit (complete; C++20 dynamic bit vector with checked set/reset/flip/test, population count, and set-bit iteration; 17 regression checks; GitHub Actions run #1 `51331840649` succeeded on 2026-12-23: Release configuration, strict-warning build, CTest 1/1, and demo output verified)
- [x] 56 — BitSetOps (complete; fetched branch source independently built with GNU C++ 14.2.0 Release and strict warnings, CTest 1/1 and 13 checks passed; GitHub Actions run #5 `51366630386` succeeded on 2026-12-23 with Release configuration, strict-warning build, regression tests, and demo output `union=6 intersection=2 difference=2`)
- [x] 57 — RingBufferKit (complete; C++20 fixed-capacity byte ring buffer, API, demo, CMake, regression tests, architecture/learning/run guide; exact committed source independently built with GNU C++ 14.2.0 Release and strict warnings, CTest 1/1 passed and demo output verified; GitHub Actions run #1 `51393166209` succeeded on 2026-12-23: checkout, Release configure, strict-warning build, regression tests, and demonstration all passed)
- [x] 58 — ByteDeque (complete; fixed-capacity C++20 double-ended byte deque with O(1) push/pop at both ends, CMake, demo, and regression suite; GNU C++ 14.2.0 Release build with strict warnings passed locally, CTest 1/1 and 38 checks passed, demo output verified; GitHub Actions run #1 `51417149342` succeeded on 2026-12-23: Release configure, strict-warning build, regression tests, and demonstration all passed)
- [x] 59 — ByteMinHeap (complete; bounded C++20 byte min-heap with reusable API, demo, CMake, regression tests, architecture/learning/run guide; GitHub Actions run #1 `51429853973` succeeded on 2026-12-24: Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed; no separate local run claimed)
- [x] 60 — ByteMaxHeap (complete; bounded C++20 max-heap with reusable API, demo, CMake, regression tests, architecture/learning/run guide; GitHub Actions run #1 `51451223572` succeeded on 2026-12-23: Release configure, strict-warning build, regression tests, demonstration, and job completion all passed; no separate local run claimed)
- [x] 61 — ByteHeapify (complete; C++20 min/max heap construction and validation library, demo, CMake, regression tests, architecture/learning/run guide; independently reproduced GNU C++ 14.2.0 Release build with strict warnings and 10 checks passed locally; GitHub Actions run #1 `51471756232` succeeded on 2026-12-24: Release configure, strict-warning build, regression tests, demonstration, and job completion all passed)
- [x] 62 — ByteHeapSort (complete; C++20 in-place ascending/descending heap sort, reusable API, demo, CMake, regression tests, architecture/learning/run guide; GitHub Actions run #1 `51481040272` succeeded on 2026-12-24: Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed; no separate local run claimed)
- [x] 63 — ByteTopK (complete; C++20 top-K byte selection using `std::nth_element`, reusable API, demo, CMake, five regression scenarios, architecture/learning/run guide; GitHub Actions run #2 `51499683861` succeeded on 2026-12-24: Release configure, strict-warning build, CTest, demonstration, and job cleanup all passed; initial demo-path quoting failure corrected in workflow commit `b0d6fce17bd66fc25789d7229d26d7688158ae2e`; no separate local run claimed)
- [x] 64 — ByteKth (complete; C++20 one-based kth-largest byte selection using `std::nth_element`, reusable API, demo, CMake, ten regression checks, architecture/learning/run guide; local GNU C++20 strict-warning build, 10 checks, and demo passed on 2026-12-24; GitHub Actions run #1 `51508437435` succeeded: Release configuration, strict-warning build, CTest, demonstration, and cleanup all passed)
- [x] 65 — ByteMedian (complete; C++20 median selection using `std::nth_element`, reusable API, demo, ten regression checks, CMake, architecture/learning/run guide; GNU C++ 14.2.0 Release build, CTest 1/1, ten checks, and demo passed locally; GitHub Actions run #1 `51508605309` succeeded on 2026-12-24: Release configure, strict-warning build, regression tests, demonstration, and cleanup all passed)
- [x] 66 — BytePercentile (complete; C++20 nearest-rank percentile selection, reusable API, CMake, demo, 11 regression checks, architecture and run guide committed; local GNU C++ 14.2.0 Release build, CTest 1/1, 11 checks, and demo passed on 2026-12-24; GitHub Actions run #1 `51516802732` succeeded on 2026-12-24: Release configuration, strict-warning build, regression tests, demonstration, and job cleanup all passed)
- [x] 67 — ByteQuartiles (complete; C++20 nearest-rank Q1/median/Q3 library, demo, CMake, 12 regression checks, architecture and run guide committed; matching implementation snapshot built locally with GNU C++ 14.2.0, strict warnings, CTest 1/1 and demo verified; GitHub Actions run #2 `51525285457` succeeded on 2026-12-24)
- [x] 68 — ByteFrequency (complete; C++20 256-bin byte histogram library, demo, CMake, eight regression checks, architecture and run guide committed; matching source/test snapshot built with GNU C++ 14.2.0 Release and strict warnings, CTest 1/1 and demo verified locally on 2026-12-24; GitHub Actions run #1 `51525447470` succeeded on 2026-12-24: Release configuration, strict-warning build, regression tests, demonstration, and job cleanup all passed)
- [x] 69 — ByteEntropy (complete; C++20 Shannon byte-entropy library, demo, CMake, eight regression checks, architecture, beginner-to-advanced explanation and run guide; matching source snapshot independently compiled with GNU C++20 strict warnings, all eight checks passed, demo output verified, and GitHub Actions run #1 `51534374001` succeeded on 2026-12-24)
- [x] 70 — ByteRuns (complete; C++20 consecutive-byte-run analyzer with reusable API, demo, CMake, six regression scenarios, architecture, beginner-to-advanced explanation, and click-by-click run guide; independently fetched branch source rebuilt locally with GNU C++ 14.2.0 Release and strict warnings, CTest 1/1 and 12 regression checks passed, demo output `runs=4 longest_run=4` verified; GitHub Actions run #1 `51545255339` succeeded on 2026-12-24)
- [x] 71 — ByteRunLength (complete; C++20 RLE encoder/decoder, validation, demo, 13 regression checks, CMake, architecture, beginner-to-advanced explanation, and click-by-click run guide; GNU C++ 14.2.0 Release build with strict warnings, CTest 1/1, 13 checks and round-trip demo passed locally on 2026-12-24; GitHub Actions run #2 `51564326223` succeeded on 2026-12-24 with Release configuration, strict-warning build, regression tests, demonstration, and job cleanup)
- [x] 72 — ByteUnique (complete; stable first-occurrence byte deduplication library, demo, CMake, 13 always-active regression checks, architecture, beginner-to-advanced explanation, and Linux/macOS/Windows run guide; recorded local GNU C++ 14.2.0 Release verification with strict warnings, CTest 1/1 and 13 checks; GitHub Actions run #1 `51584218796` succeeded on 2026-12-24: Release configuration, strict-warning build, regression tests, demonstration, and job cleanup all passed)
- [x] 73 — ByteMerge (complete; C++20 sorted-byte merge API, two-pointer implementation, demo, CMake, 12 always-active regression checks, architecture, beginner-to-advanced explanation, and Linux/macOS/Windows run guide; initial hosted demo-path quoting failure corrected; added pre-addition vector max_size guard and documented std::length_error; GNU C++ 14.2.0 Release build with -Wall -Wextra -Wpedantic -Werror, CTest 1/1, 12 checks, and demo verified locally on 2026-12-24; GitHub Actions ByteMerge run #7 `51614461330` succeeded on 2026-12-24: Release configure, strict-warning build, regression tests, demonstration, and job completion all passed)
- [x] 74 — ByteIntersection (complete; C++20 sorted multiset-intersection library with duplicate multiplicity capped at the minimum input frequency, two-pointer implementation, demo, CMake, 12 regression scenarios, architecture, beginner-to-advanced explanation, and Linux/macOS/Windows run guide committed; local GNU C++ 14.2.0 Release verification recorded with strict warnings, CTest 1/1 and demo `intersection=02 02 05`; GitHub Actions run #2 `51614768761` succeeded on 2026-12-24: Release configuration, strict-warning build, regression tests, demonstration, and job completion passed)
- [x] 75 — ByteDifference (complete; C++20 sorted multiset-difference library with one-for-one duplicate cancellation, validated two-pointer implementation, demo, CMake, 13 always-active regression checks, architecture, beginner-to-advanced explanation, and Linux/macOS/Windows click-by-click run guide; GitHub Actions ByteDifference run #2 `51624086440` succeeded on 2026-12-24: Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed; no separate local execution claimed)
- [x] 76 — ByteSymmetricDifference (complete; C++20 sorted multiset symmetric-difference API, duplicate-frequency comparison, demo, CMake, 12 always-active regression checks, architecture, beginner-to-advanced explanation, and Linux/macOS/Windows run guide; matching source/test snapshot compiled with GNU C++ 14.2.0 and strict warnings, all 12 checks and demo passed; GitHub Actions run #2 `51633783542` succeeded on 2026-12-24: Release configure, strict-warning build, regression tests, demonstration, and job cleanup all passed)
- [x] 77 — ByteUnion (complete; C++20 sorted multiset union; GNU C++ 14.2.0 Release build, CTest 1/1, 13 regression checks, demo, and GitHub Actions run #3 `51652345328` succeeded on 2026-12-24)
- [x] 78 — ByteSubset (complete; C++20 sorted multiset-subset checker; Release build, CTest 1/1, 17 regression checks, demo, and GitHub Actions run #2 `51669565028` succeeded on 2026-12-25)
- [x] 79 — ByteDisjoint (complete; C++20 sorted-byte disjointness checker; GNU C++ 14.2.0 Release build, CTest 1/1, 15 regression checks, and demo verified locally; GitHub Actions run #1 `51723752836` succeeded on 2026-12-25)
- [x] 80 — ByteOverlap (complete; C++20 distinct common-byte counter; Release build, CTest 1/1, 16 regression checks, and demo verified locally; corrected executable-path quoting; GitHub Actions run #6 `51700977363` succeeded on 2026-12-25)
- [x] 81 — ByteMembership (complete; C++20 sorted-byte membership API using binary search; Release build, CTest 1/1, 16 regression checks, and demo verified locally; GitHub Actions run #3 `51709178255` succeeded on 2026-12-25)
- [x] 82 — ByteLowerBound (complete; C++20 sorted-byte lower-bound/insertion-index API; Release build, CTest 1/1, 17 regression checks, and demo verified locally; GitHub Actions run #2 `51716851760` succeeded on 2026-12-25)

> **Historical sequential checkpoint:** This note records the earlier Project 84 milestone; see the current checkpoint at the top of this README.
- [x] 83 — ByteUpperBound (complete; C++20 sorted-byte upper-bound API; local GNU C++ 14.2.0 Release build, CTest 1/1, 19 regression checks, and demo passed; GitHub Actions run #2 `51730979577` succeeded on 2026-12-25 after the MSVC warning-portability update)
- [x] 84 — ByteEqualRange (complete; C++20 equal-range API, demo, CMake, 20 regression checks, architecture/learning/run guide; GNU C++ 14.2.0 Release build, CTest 1/1, and demo verified locally; GitHub Actions run #2 `51738281233` succeeded on 2026-12-25)
- [x] 85 — ByteBinarySearch (complete; local Release build, CTest 1/1, 19 regression checks, and hosted GitHub Actions run #1 `51746738300` succeeded)
- [x] 86 — ByteMultiSearch (complete; local Release build, CTest 1/1, 20 regression checks, and hosted GitHub Actions run #1 `51754991353` succeeded)
- [x] 87 — ByteIndexMap (complete; local Release build, CTest 1/1, 27 regression checks, and hosted GitHub Actions run #2 `51755296589` succeeded)
- [x] 88 — BytePositions (complete; local Release build, CTest 1/1, 15 regression checks, and hosted GitHub Actions run #4 `51769917834` succeeded)
- [x] 89 — BytePositionSelect (complete; local reconstructed Release build, CTest 1/1, 15 regression checks, and hosted GitHub Actions run #4 `51777281252` succeeded)
- [x] 90 — BytePositionRank (complete; local reconstructed Release build, CTest 1/1, 20 regression checks, and hosted GitHub Actions run #2 `51784470763` succeeded)
- [x] 91 — BytePositionSeek (complete; local GNU C++ 14.2.0 Release build, CTest 1/1, 22 regression checks, demo, and GitHub Actions runs #3 `51791853005`, #4 `51792031013`, and #5 `51792141000` succeeded on 2026-12-25)
- [x] 92 — BytePositionWindow (complete; GitHub Actions run #3 `51799056192` passed on 2026-12-25)
- [x] 93 — ByteDistinctWindow (complete; 17 always-active regression checks and GitHub Actions run #1 `51806179206` succeeded on 2026-12-25; no local execution claimed)
- [x] 94 — ByteWindowFrequency
- [x] 95 — ByteWindowEntropy (complete; hosted GitHub Actions run #2 `51820786302` succeeded on 2026-12-25; no local execution claimed)
- [x] 96 — ByteWindowMode (complete; hosted GitHub Actions run #2 `51828371636` succeeded on 2026-12-25; 24 regression assertions; no local execution claimed)
- [x] 97 — ByteWindowQuantile (complete; 21 always-active regression assertions; first CI run caught an incorrect duplicate-rank expectation, corrected in `257df04d`; GitHub Actions run #4 `51836319998` succeeded on 2026-12-25; no local execution claimed)
- [x] 98 — ByteWindowMoments (complete; 23 regression assertions; GitHub Actions run #3 `51843336669` succeeded on 2026-12-26; no separate local run claimed)
- [x] 99 — ByteWindowSkewness (complete; 25 always-active regression checks; GitHub Actions run #2 `51850229045` succeeded on 2026-12-26; no separate local run claimed)
- [x] 100 — ByteWindowKurtosis
- [x] 101 — ByteWindowJarqueBera (complete; 21 always-active regression checks; GitHub Actions run #1 `51864060611` succeeded on 2026-12-26: Release configuration, strict-warning build, CTest 1/1, demonstration, and job completion passed; no separate local run claimed)
- [x] 102 — ByteWindowCorrelation (complete; 23 always-active regression checks; GitHub Actions run #1 `51877362384` succeeded on 2026-12-26: GNU C++ 15.2.0 Release configuration, strict-warning build, CTest 1/1, and demonstration passed; no separate local run claimed)
- [x] 103 — ByteWindowLinearRegression (complete; 25 always-active regression checks; local GNU C++ 14.2.0 Release build, strict-warning compilation, CTest 1/1, demo, and hosted GitHub Actions run #1 `51883369135` passed on 2026-12-26)
- [x] 104 — ByteWindowRegressionDiagnostics (complete; 25 always-active regression assertions; local GNU C++ 14.2.0 Release build, strict-warning compilation, CTest 1/1, and demo passed; hosted GitHub Actions run #1 `51889363253` succeeded on 2026-12-26)
- [x] 105 — ByteWindowErrorHistogram
- [x] 106 — ByteWindowErrorQuantiles (complete; 20 regression assertions; GNU C++ 14.2.0 Release build with strict warnings, CTest 1/1, all assertions and demonstration passed locally; GitHub Actions run #1 `51908672099` succeeded on 2026-12-26).
- [x] 107 — ByteWindowErrorOutliers (complete; 18 regression assertions; local and hosted verification recorded above)
- [x] 108 — ByteWindowErrorMAD (complete; 19 regression assertions; hosted CMake/CTest verification recorded above; local compiler verification recorded above)
- [x] 109 — ByteWindowErrorTransitions (complete; 24 local regression assertions; local GNU C++ 14.2.0 Release build, strict-warning compilation, CTest 1/1 and demo passed; hosted GitHub Actions run #1 `51933721507` succeeded on 2026-12-26)
- [x] 110 — ByteWindowErrorRuns (complete; 18 local regression assertions; local GNU C++ 14.2.0 Release build, strict-warning compilation, CTest 1/1 and demo passed; hosted GitHub Actions run #1 `51940147838` succeeded on 2026-12-26)
- [x] 111 — ByteWindowErrorRunStats (complete; local Release build, CTest 1/1, 22 assertions, and hosted GitHub Actions run #1 succeeded)
- [x] 112 — ByteWindowErrorRunDistribution (complete; local Release build, CTest 1/1, 23 assertions, and hosted GitHub Actions run 51960758963 passed)
- [x] 113 — ByteWindowErrorRunEntropy (complete; local Release build, CTest 1/1, 34 regression assertions, demonstration, and hosted GitHub Actions run 51974566427 passed)
- [x] 114 — ByteWindowErrorRunAutocorrelation (complete; 20 local regression assertions, GNU C++ 14.2.0 Release build, CTest 1/1, demonstration, and hosted GitHub Actions run #1 `51981638450` all passed on 2026-12-26)
- [x] 115 — ByteWindowErrorRunMagnitudeCorrelation (complete; 18 local assertions, CTest 1/1, Release strict-warning build, demo, and hosted GitHub Actions run 51996103367 passed)
- [x] 116 — ByteWindowErrorRunMagnitudeProfile (complete; 24 local assertions, CTest 1/1, Release strict-warning build, demo, and hosted GitHub Actions run 52010897522 passed)
- [ ] 117–1000 — Not started; continue strictly sequentially

### Python

- [ ] 1–1000 — Starts after C++ Project 1000



## Completed project: C++ Project 19 — CidrCalc

CidrCalc is a dependency-free C++20 IPv4 CIDR calculator. It parses dotted-decimal IPv4/prefix input, calculates network and broadcast addresses, reports total and usable address counts, and optionally checks whether another IPv4 address belongs to the block. It handles /0 without a 32-bit shift overflow, and applies the point-to-point /31 and host-route /32 address-count conventions. IPv6 and live network inspection are out of scope.

The project includes a reusable library API, CLI, CMake build, tests for /0, /24, /31, /32, membership, malformed octets, and invalid prefixes, sample input, project summary, architecture notes, beginner-to-advanced explanation, click-by-click run guide, and a GitHub Actions workflow at `.github/workflows/cidrcalc.yml`.

### Verification record

GitHub Actions CidrCalc run #1 (run ID `50668511816`, commit `8ba985bc05dc425904d9b860007722b55c9f7cc4`) completed successfully on 2026-12-21. The `build-test` job completed with conclusion `success`: CMake Release configuration, compilation with warnings treated as errors, CTest, and CLI smoke checks all passed. The job's configure, build, test, and CLI steps each reported success. This is hosted CI evidence; no separate local run is claimed in this update. Project 19 is complete. Project 20 (GlobScout) is complete; its hosted verification is recorded below.

## Completed project: C++ Project 17 — HexCodec

HexCodec is a C++20 byte-to-hexadecimal encoder and hexadecimal decoder. The reusable library is binary-safe, emits lowercase hex, accepts upper/lowercase input, and rejects odd-length or malformed input. Source, CMake, tests, sample, summary, architecture, beginner-to-advanced explanation, and click-by-click run guide are committed.

### Verification record

GitHub Actions HexCodec run #1 (run ID `50643252043`, commit `e0ac2f1ab104b00e968ebdfb57bda5784e3a210b`) completed successfully on 2026-12-20. The workflow configured a Release CMake build, built the library, CLI, and test target, ran CTest, and checked the `Hello` encode/decode CLI round trip. All workflow steps passed. This is hosted CI evidence; no separate local run is claimed in this update.

## Completed project: C++ Project 16 — RadixKit

RadixKit converts signed 64-bit decimal integers to bases 2 through 36. Its reusable library safely handles zero, negative values, and INT64_MIN without signed overflow; the CLI uses strict `std::from_chars` parsing. Source, tests, CMake, sample, summary, architecture, beginner-to-advanced explanation, and click-by-click run guide are included.

### Verification record

Built locally with GNU C++ 14.2.0 in Release mode using strict warnings; CTest passed 1/1; CLI checks for 255 to hexadecimal and -42 to binary passed. GitHub Actions RadixKit run #1 (run ID `50643090228`, commit `53492dcb41c8a8142defefb0b366ffa69f8217b5`) completed successfully on 2026-12-20. Configure, build, CTest, and both CLI checks passed.

## Completed project: C++ Project 15 — TextFlow

TextFlow is a local-first C++20 text reflow utility for files or standard input. It normalizes whitespace, wraps output to a configurable byte width (1–100000), preserves blank-line paragraph separators, and splits overlong tokens into width-sized chunks. It includes a reusable stream API, CLI, CMake build, sample input, tests for wrapping boundaries, whitespace, long tokens, paragraph/blank-line behavior, empty input, width one, and zero-width rejection, plus summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

### Verification record

Verified on 2026-12-20 with GNU C++ 14.2.0 locally: Release configure/build with strict warnings succeeded; CTest passed 1/1; CLI standard-input output, invalid-width exit code 2, and missing-file exit code 2 were checked. GitHub Actions TextFlow run #3 (run ID `50642937922`, commit `fe9102c989a33c57f10f6243c02a14967eea69b6`) completed successfully. Configure, strict-warning build, CTest, CLI output, and invalid-width checks all passed. Width is measured in bytes rather than Unicode terminal display columns.

## Completed project: C++ Project 14 — DirAtlas

DirAtlas is a local-first C++20 directory inventory utility. It reports regular-file and directory counts, aggregate file bytes, and extension frequencies for an immediate directory or recursive traversal. It uses `std::filesystem` and has no third-party runtime dependencies. Local verification on GNU C++ 14.2.0: Release configure/build succeeded with `-Wall -Wextra -Wpedantic -Werror`; CTest passed 1/1; sample CLI inventory and recursive CLI smoke checks ran successfully. Hosted GitHub Actions has not yet been verified.

Project 14 includes source, a reusable API, CLI, CMake, automated tests for shallow and recursive traversal, extensionless files, byte totals, and invalid roots, plus summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

## Previous completed project: C++ Project 13 — LineScout

LineScout is a local-first C++20 line-oriented literal text search utility. It searches a named file or standard input, prints matching lines with 1-based line numbers, supports optional ASCII case-insensitive matching, and exposes a reusable stream-based API. It reads one line at a time and uses only the C++ standard library.

Project 13 includes CMake configuration with strict GNU/Clang warnings, library and CLI source, sample input, automated tests for exact matching, line numbering, case-insensitive matching, empty input, empty queries, unterminated final lines, long-query/no-match behavior, and result-counter reset. The project also includes its summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

### Verification record

The GitHub Actions workflow `.github/workflows/linescout.yml` completed successfully on 2026-12-20. Run #4 (commit `a3c480cb4d00fd6bca05dbd31a5c4eccbd572bc4`) reported conclusion `success`; its workflow configures a Release CMake build, compiles with strict warnings, runs CTest, and checks matching and no-match CLI exit codes. The earlier failed runs were caused by a sample query that did not match; the query was corrected to `warning`, and the subsequent run passed.

## Previous completed project: C++ Project 12 — WordWeaver

WordWeaver is a local-first C++20 word-frequency counter. It streams a file or standard input, normalizes ASCII alphanumeric tokens to lowercase, retains apostrophes inside tokens, and prints alphabetically ordered tab-separated counts. It uses only the C++ standard library.

Project 12 includes:
- CMake build configuration with strict GNU/Clang warnings.
- Reusable stream-counting API and command-line interface.
- Tests for case folding, repeated words, apostrophes, empty input, punctuation/whitespace separators, and a final token without a trailing delimiter.
- Sample input.
- Summary, architecture, beginner-to-advanced explanation, and click-by-click run guide.

### Verification record

Built locally with GNU C++ 14.2.0 in Release mode using CMake. Compilation succeeded with -Wall -Wextra -Wpedantic -Werror; CTest passed 1/1. The sample file produced alphabetically ordered counts (including tools = 3 and practical = 2). A standard-input smoke test for Hello hello world produced hello 2 and world 1. The corrected CLI and test files were fetched back from the target branch and checked for proper newline/tab escaping. Hosted GitHub Actions status for Project 12 has not been verified.

## Completed project: C++ Project 22 — SemVerKit

SemVerKit is a C++20 Semantic Versioning 2.0.0 parser and precedence comparator. It validates numeric core components, prerelease identifiers, and build metadata; rejects leading-zero numeric components and malformed identifiers; compares prerelease numeric identifiers without integer overflow; and ignores build metadata for precedence. It includes a reusable library, CLI, CMake build, parser and ordering tests, sample versions, summary, architecture notes, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow at `.github/workflows/semverkit.yml`.

### Verification record

SemVerKit source, tests, documentation, and CI workflow have been committed. GitHub Actions SemVerKit run #1 (run ID `50707384405`, source commit `a992bf21d0661a60e9541b66c6089cb628dbf1b2`) completed successfully on 2026-12-21. The `build-test` job completed with conclusion `success`; Release CMake configuration, strict-warning compilation, CTest, and all CLI smoke checks passed. Each substantive workflow step reported success. This is hosted CI evidence; no separate local run is claimed. Project 22 is complete; Project 23 (ExprCraft) is now complete after successful hosted CI verification.

## Completed project: C++ Project 23 — ExprCraft

ExprCraft is a dependency-free C++20 arithmetic-expression evaluator supporting decimal numbers, unary signs, parentheses, and +, -, *, /. It uses a recursive-descent parser with conventional precedence, a reusable result/error API, CLI, CMake build, tests for precedence, parentheses, unary signs, decimals, whitespace, division by zero, malformed input, empty input, and overflow, plus sample expressions, summary, architecture, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow at `.github/workflows/exprcraft.yml`.

### Verification record

GitHub Actions ExprCraft run #1 (run ID `50720731013`, commit `62d7604b4c59af86efd156d5f0743b41222448d9`) completed successfully on 2026-12-21. The `build-test` job completed with conclusion `success`; Release CMake configuration, strict-warning compilation, CTest, and CLI smoke checks all passed. Each substantive workflow step reported success. This is hosted CI evidence; no separate local run is claimed. Project 23 is complete.

## Completed project: C++ Project 24 — RangeForge

RangeForge is a dependency-free C++20 utility that parses comma-separated unsigned 64-bit integer values and inclusive ranges, sorts them, and merges overlapping or adjacent intervals. It includes a reusable library API, CLI, CMake build, regression tests for parsing, malformed inputs, overflow, sorting, overlap, adjacency, and UINT64_MAX boundaries, sample input, summary, architecture notes, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow at `.github/workflows/rangeforge.yml`.

### Verification record

GitHub Actions RangeForge run #1 (run ID `50735235773`, source commit `d6d3a45a4cfd38024bb4b6b638b923810f0c5d5a`) completed successfully on 2026-12-21. The `build-test` job completed with conclusion `success`; CMake configuration, compilation, CTest, and CLI smoke test all reported success. This is hosted CI evidence; no separate local execution is claimed. Project 24 is complete. Project 25 (StreamStats) is complete; its local and hosted CI verification is recorded below.

## Completed project: C++ Project 25 — StreamStats

StreamStats is a dependency-free C++20 streaming statistics tool. It reads one finite number per non-empty line from a file or standard input and reports count, mean, minimum, maximum, population variance, and sample variance using Welford's online algorithm. It includes a reusable library, CLI, CMake build, tests, sample input, summary, architecture notes, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow at .github/workflows/streamstats.yml.

### Verification record

On 2026-12-21, built locally with GNU C++ 14.2.0 using a Release CMake configuration and strict warnings-as-errors. CTest passed 1/1. CLI checks passed for the sample file, standard input, and rejection of an invalid second line with a line-numbered diagnostic. GitHub Actions StreamStats CI run #1 (run ID 50751081342, corrected workflow commit 8fcd5d6df3e621c237b8379563aabfab982c0e2b) completed successfully on 2026-12-21. Configure, build, CTest, sample CLI, and invalid-input CLI steps all reported success. The initial workflow definition failed before creating a job; the workflow was corrected and the subsequent run passed. Project 25 is complete.

## Completed project: C++ Project 26 — PathWeave

PathWeave is a dependency-free C++20 lexical normalizer for portable relative paths. It collapses repeated separators and \. components, resolves parent components, and rejects absolute paths, drive prefixes, NUL bytes, and root escapes. It includes a reusable library, CLI, CMake build, regression tests, sample input, summary, architecture, beginner-to-advanced guide, click-by-click run guide, and GitHub Actions workflow at `.github/workflows/pathweave.yml`. The first hosted GitHub Actions run (#1, run ID `50760080088`, source commit `fe0e4524fbc693b93c73f6ad173217bbc99c3828`) correctly caught a multi-character literal in the NUL check under warnings-as-errors. The source was fixed to use the single-character `\\0` literal in commit `571da918a1b774a9cf56e275577fe0fc782b007f`; the existing regression suite includes an embedded-NUL case. The corrected source passed GitHub Actions run #3 (run ID `50768728064`, commit `571da918a1b774a9cf56e275577fe0fc782b007f`) on 2026-12-21: Release CMake configure, strict-warning compilation, CTest, CLI normalization, and CLI root-escape rejection all succeeded. I also rebuilt the fetched corrected source and tests locally with GNU C++ 14.2.0; CTest passed 1/1 and both CLI smoke checks passed. Project 26 is complete; Project 27 has not started.

## Project layout

Each numbered project uses:
- project/ — source code, build configuration, tests, and sample data
- summary of the project/ — purpose, features, scope, and limitations
- working and structure/ — architecture, components, data flow, and complexity
- explaination/ — learning material from fundamentals to advanced concepts
- guide how to run it/ — setup and run instructions

## Quality policy

A project is marked complete only after its source, documentation, and available tests are present and checked. Test results are reported only when actually run. Planned projects are not represented as completed work. Prefer free/open-source tools and local execution; do not create empty placeholder directories for future projects.

Work is maintained on the development/project-series branch.

## Project links

- [C++ Project 66 — BytePercentile](cpp/project%2066/)
- [C++ Project 67 — ByteQuartiles](cpp/project%2067/)
- [C++ Project 68 — ByteFrequency](cpp/project%2068/)
- [C++ Project 65 — ByteMedian](cpp/project%2065/)
- [C++ Project 64 — ByteKth](cpp/project%2064/)
- [C++ Project 63 — ByteTopK](cpp/project%2063/)
- [C++ Project 62 — ByteHeapSort](cpp/project%2062/)
- [C++ Project 61 — ByteHeapify](cpp/project%2061/)\n- [C++ Project 60 — ByteMaxHeap](cpp/project%2060/)\n- [C++ Project 57 — RingBufferKit](cpp/project%2057/)\n- [C++ Project 53 — VarIntKit](cpp/project%2053/)
- [C++ Project 50 — BitGap](cpp/project%2050/)
- [C++ Project 49 — BitRank](cpp/project%2049/)
- [C++ Project 48 — BitBounds](cpp/project%2048/)
- [C++ Project 47 — BitHamming](cpp/project%2047/)
- [C++ Project 46 — BitWindow](cpp/project%2046/)
- [C++ Project 45 — AlignKit](cpp/project%2045/)
- [C++ Project 44 — BitScanKit](cpp/project%2044/)
- [C++ Project 43 — BitFlagKit](cpp/project%2043/)
- [C++ Project 42 — BitParity](cpp/project%2042/)
- [C++ Project 27 — DelimCheck](cpp/project%2027/)
- [C++ Project 26 — PathWeave](cpp/project%2026/)
- [C++ Project 25 — StreamStats](cpp/project%2025/)
- [C++ Project 24 — RangeForge](cpp/project%2024/)
- [C++ Project 23 — ExprCraft](cpp/project%2023/)
- [C++ Project 22 — SemVerKit](cpp/project%2022/)
- [C++ Project 21 — ByteSketch](cpp/project%2021/)
- [C++ Project 20 — GlobScout](cpp/project%2020/)
- [C++ Project 19 — CidrCalc](cpp/project%2019/)
- [C++ Project 18 — CsvPeek](cpp/project%2018/)
- [C++ Project 17 — HexCodec](cpp/project%2017/)
- [C++ Project 16 — RadixKit](cpp/project%2016/)
- [C++ Project 15 — TextFlow](cpp/project%2015/)
- [C++ Project 14 — DirAtlas](cpp/project%2014/)
- [C++ Project 13 — LineScout](cpp/project%2013/)
- [C++ Project 12 — WordWeaver](cpp/project%2012/)
- [C++ Project 11 — ByteCount](cpp/project%2011/)
- [C++ Project 10 — DiffCraft](cpp/project%2010/)
- [C++ Project 9 — HashTrail](cpp/project%209/)
- [C++ Project 8 — IniCraft](cpp/project%208/)
- [C++ Project 7 — HexaView](cpp/project%207/)
- [C++ Project 6 — JsonScope](cpp/project%206/)
- [C++ Project 5 — CacheCraft](cpp/project%205/)
- [C++ Project 4 — TabularForge](cpp/project%204/)
- [C++ Project 3 — LogLens](cpp/project%203/)
- [C++ Project 2 — TaskForge](cpp/project%202/)
- [C++ Project 1 — PulseSearch](cpp/project%201/)


## Completed project: C++ Project 18 — CsvPeek

CsvPeek is a C++20 CSV stream parser with quoted-field, embedded-comma, doubled-quote, empty-field, CRLF, and final-record handling. It includes a reusable parsing API, file/stdin CLI, CMake build, sample CSV, automated test executable, summary, architecture notes, beginner-to-advanced explanation, and click-by-click run guide. A GitHub Actions workflow was added at `.github/workflows/csvpeek.yml`. The source and tests have been committed.

### Verification record

GitHub Actions CsvPeek run #4 (run ID `50656422743`, commit `6ef3aeaa64d7afb2074d55b84eb8ba6fe4497c64`) completed successfully on 2026-12-20. The `build-test` job completed with conclusion `success`: CMake Release configuration, build with warnings as errors, CTest, and CLI smoke test all passed. The run's job and every substantive step reported success. This is hosted CI evidence; no separate local run is claimed in this update. Project 18 is complete; Project 19 has not started.


## Completed project: C++ Project 20 — GlobScout

GlobScout is a dependency-free C++20 wildcard-pattern matcher for candidate strings. It supports `*` (zero or more bytes), `?` (exactly one byte), and backslash escaping for literal `*`, `?`, or `\\`. It deliberately matches bytes rather than Unicode code points and does not traverse the filesystem. The project includes a reusable library, CLI, CMake build, tests for empty strings, wildcard boundaries, escaping, malformed trailing escapes, and repeated stars, plus sample input, summary, architecture notes, beginner-to-advanced explanation, and click-by-click run guide.

### Verification record

Project 20 source, tests, documentation, and GitHub Actions workflow are committed. GitHub Actions GlobScout run #3 (run ID `50682025711`, code commit `89be72c076bb8102dae38f3b8c29c56671dd4e94`) completed successfully on 2026-12-20. The Release CMake configuration, warnings-as-errors build, CTest, and CLI smoke checks all passed. This is hosted CI evidence; no separate local run is claimed. Project 20 is complete; Project 21 has not started.


## Completed project: C++ Project 21 — ByteSketch

ByteSketch is a dependency-free C++20 command-line utility that analyzes files or standard input as raw bytes. It reports total bytes, printable ASCII bytes, ASCII whitespace, zero bytes, a 256-entry frequency histogram through its library API, and Shannon entropy in bits per byte. It uses binary-safe streaming, a reusable library API, CLI, CMake build, deterministic tests, sample input, project summary, architecture notes, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow at `.github/workflows/bytesketch.yml`.

### Verification record

GitHub Actions ByteSketch run #3 (run ID `50693961668`, commit `16990ecab83ba96026e240e362311baf502827ec`) completed successfully on 2026-12-20. The `build-test` job conclusion was `success`; Release CMake configuration, warnings-as-errors build, CTest, and CLI smoke tests all completed successfully. This is hosted CI evidence; no separate local execution is claimed. Projects 21 (ByteSketch), 22 (SemVerKit), 23 (ExprCraft), 24 (RangeForge), 25 (StreamStats), and 26 (PathWeave) are complete. Project 27 has not started.


## Completed project: C++ Project 27 — DelimCheck

DelimCheck is a dependency-free C++20 delimiter validator for parentheses, square brackets, and braces. It ignores delimiters inside single- and double-quoted strings, honors backslash escapes inside strings, and ignores the remainder after a // comment marker. It reports the first structural error with a zero-based byte offset. It is a lightweight lexical checker, not a full programming-language parser.

The project includes a reusable validation API with structured diagnostics, a file/stdin CLI, CMake configuration, regression tests, sample input, project summary, architecture notes, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow at `.github/workflows/delimcheck.yml`.

### Verification record

Built locally in Release mode with the available C++ compiler and strict GNU/Clang warnings configured; CTest passed 1/1 on 2026-12-21. GitHub Actions DelimCheck run #1 (run ID `50780086468`, source commit `f9d756afe0a34b5f3a93de125b69e165ae7a352b`) completed successfully on 2026-12-21. The `build-test` job completed with conclusion `success`; checkout, CMake configuration, compilation, CTest, and CLI smoke checks all reported success. This is hosted CI evidence; local CTest was also run independently. Projects 27 and 28 (ArgCraft) are complete.


## Completed project: C++ Project 28 — ArgCraft

ArgCraft is a dependency-free C++20 command-line argument parser. This increment adds separate and equals-form long/short value options, consistent duplicate detection for name/times/loud, strict 1–100 repeat-count validation with std::from_chars, positional argument handling, and the -- end-of-options marker. Tests use an always-active CHECK helper rather than assert, so checks remain enabled in Release builds. The project includes the reusable parser, CLI, CMake, 15 parser regression scenarios, project summary, architecture, beginner-to-advanced guide, and click-by-click Linux/Windows run guide. Local GNU C++ 14.2.0 Release configure/build succeeded, CTest passed 1/1, CLI equals-form output matched, and invalid count returned exit code 2. GitHub Actions run #2 (run ID `50809369782`, source commit `67ea13e43d7746e93b2fb1f515d2e9715c649572`) completed successfully on 2026-12-21. Release CMake configure, strict-warning build, CTest, and CLI smoke checks all passed. Local Release configure/build, CTest 1/1, equals-form CLI output, and invalid-input exit-code checks also passed. Project 28 is complete; Project 29 (FileStamp) is complete after hosted CI verification.

- [C++ Project 28 — ArgCraft](cpp/project%2028/)


## Completed project: C++ Project 29 — FileStamp

FileStamp is a dependency-free C++20 streaming FNV-1a 64-bit fingerprint utility for files and standard input. It reports a fixed-width hexadecimal fingerprint and byte count, processes binary data in fixed 8 KiB chunks, and includes a reusable library, CLI, CMake build, regression tests, sample input, project summary, architecture notes, beginner-to-advanced learning guide, click-by-click run guide, and GitHub Actions workflow. FNV-1a is explicitly documented as non-cryptographic and unsuitable for security-sensitive integrity checks.

### Verification record

Local GNU C++ 14.2.0 Release build and CTest passed 1/1; the `hello` known-vector CLI smoke check returned `a430d84680aabd0b` and 5 bytes. GitHub Actions FileStamp run #1 (run ID `50820914095`, source commit `b861776617d7108b8f3335cd5be5a75f3be04bbe`) completed successfully on 2026-12-21. The `build-test` job completed with conclusion `success`; checkout, CMake configuration, build, CTest, CLI smoke test, and job completion all reported success. Project 29 is complete; Project 30 has not started.

- [C++ Project 29 — FileStamp](cpp/project%2029/)


## Completed project: C++ Project 30 — RunPack

RunPack is a C++20 binary-safe run-length encoding (RLE) utility. It encodes arbitrary bytes as count/value pairs with counts from 1 to 255, splitting longer runs. The reusable library, binary file/stdin CLI, CMake build, regression tests, sample input, project summary, architecture and beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow are committed.

### Verification record

Built locally with GNU C++ 14.2.0 in Release mode with strict warnings-as-errors; CTest passed 1/1. A CLI encode/decode round trip for `aaabcc` was checked byte-for-byte. Tests cover empty input, repeated bytes, binary values (including zero and 255), 256-byte run splitting, and malformed odd-length/zero-count streams. GitHub Actions RunPack run #1 (run ID `50845691043`, source commit `099db03470971388f02d8fa7a01390a8d1436ef0`) completed successfully on 2026-12-21. The `build-test` job conclusion was `success`; checkout, CMake configuration, build, CTest, CLI round trip, and job completion all reported success. Project 30 is complete; Project 31 has not started.

- [C++ Project 30 — RunPack](cpp/project%2030/)


## Completed project: C++ Project 31 — Base64Kit

Base64Kit is a dependency-free C++20 RFC 4648 Base64 encoder and decoder for binary data from files or standard input. It includes a reusable library, CLI, CMake build, known-vector and binary round-trip tests, malformed-input and canonical-padding checks, sample data, summary, architecture, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow at `.github/workflows/base64kit.yml`. The decoder rejects whitespace, URL-safe symbols, invalid padding, and non-zero unused pad bits. Base64 is encoding, not encryption.

### Verification record

Built locally with GNU C++ 14.2.0 in Release mode using `-Wall -Wextra -Wpedantic -Werror`. CTest passed 1/1 after fixing a decoder validation defect found by the RFC test vectors; the CLI encoded `hello` to `aGVsbG8=` and decoded that value back to `hello`. Regression tests cover RFC vectors, empty input, one/two/three-byte groups, binary NUL/high-bit bytes, malformed lengths, invalid characters, invalid padding, and canonical pad bits. GitHub Actions Base64Kit run #1 (run ID `50869000300`, source commit `d5f542642ad03905bf8458842e692a8010184de7`) completed successfully: Release configure, strict-warning build, CTest, and CLI round trip all passed. A follow-up test-hardening commit `350575f686290d5873a032068de7b36b7709c4e4` adds checks for output cleanup and padding in non-final blocks; GitHub Actions run #2 (run ID `50869083036`) completed successfully on 2026-12-22. The build-test job, strict-warning compilation, regression tests, and CLI encode/decode round trip all passed. Project 31 is complete; Project 32 (UriCodec) is active.

- [C++ Project 31 — Base64Kit](cpp/project%2031/)


## Completed project: C++ Project 32 — UriCodec

UriCodec is a dependency-free C++20 percent-encoding utility for individual URI components. It preserves RFC 3986 unreserved bytes and encodes other bytes as uppercase `%HH`; decoding accepts either hex case, rejects incomplete or malformed escapes, and preserves literal `+` rather than applying form-urlencoded semantics. The reusable library, binary-safe file/stdin CLI, CMake build, 14 regression checks, sample input, project summary, architecture notes, beginner-to-advanced explanation, click-by-click Linux/Windows run guide, and GitHub Actions workflow are committed.

### Verification record

GitHub Actions UriCodec run #3 (run ID `50902173524`, associated with follow-up regression-test commit `2db5aa6a7493e71add58e680d29491bb8007ff6b`) completed successfully on 2026-12-22. The `build-test` job concluded `success`; Release CMake configuration, strict-warning compilation, CTest, and CLI encode/decode round trip all passed. The 14 always-active regression checks include preserving caller output after malformed decode and reporting a diagnostic. Hosted CI was verified in run #3. I also independently configured and built the fetched source locally with GNU C++ 14.2.0 in Release mode using the repository's strict warnings; CTest passed 1/1 and the CLI `hello world` encode/decode round trip passed. Project 32 is complete; Project 33 has not started.

- [C++ Project 32 — UriCodec](cpp/project%2032/)


## Completed project: C++ Project 33 — DurationKit

DurationKit parses compact non-negative duration strings using days, hours, minutes, seconds, and milliseconds, and formats millisecond values into canonical largest-to-smallest units. It includes a C++20 reusable library, CLI, CMake build, 11 regression checks, sample input, summary, architecture/working structure, beginner-to-advanced explanation, click-by-click Linux/Windows run guide, and GitHub Actions workflow at .github/workflows/durationkit.yml.

### Verification record

Built the source with GNU C++ 14.2.0 in Release mode using -Wall -Wextra -Wpedantic -Werror. The first test run caught a real formatter defect: units were emitted smallest-to-largest. The formatter was corrected to emit days through milliseconds; the rebuilt CTest suite passed 1/1 (11 checks), and the CLI smoke test for 1h30m15s250ms produced 5415250 ms (1h30m15s250ms). GitHub Actions DurationKit run #3 (run ID `50943542475`, head commit `15b8653f32c198a6444e92eb4d93cdd515ad1b31`) completed successfully on 2026-12-22. The `build-test` job concluded `success`; Release CMake configuration, strict-warning compilation, CTest regression tests, and the CLI smoke test all passed. This is hosted CI evidence; no new local execution is claimed in this update. Project 33 is complete; Project 34 has not started.

- [C++ Project 41 — BitRotateKit](cpp/project%2041/)
- [C++ Project 38 — BitCountKit](cpp/project%2038/)
- [C++ Project 37 — Adler32Kit](cpp/project%2037/)
- [C++ Project 36 — CRC32Kit](cpp/project%2036/)
- [C++ Project 35 — ByteOrder](cpp/project%2035/)
- [C++ Project 34 — TempForge](cpp/project%2034/)
- [C++ Project 33 — DurationKit](cpp/project%2033/)

- [C++ Project 78 — ByteSubset](cpp/project%2078/)
- [C++ Project 77 — ByteUnion](cpp/project%2077/)
- [C++ Project 76 — ByteSymmetricDifference](cpp/project%2076/)
- [C++ Project 75 — ByteDifference](cpp/project%2075/)
- [C++ Project 74 — ByteIntersection](cpp/project%2074/)
- [C++ Project 73 — ByteMerge](cpp/project%2073/)
- [C++ Project 72 — ByteUnique](cpp/project%2072/)


## Historical roadmap checkpoint — 2026-12-25

- C++ Projects 1–84 are complete; Python Projects 1–1000 remain not started.
- C++ Project 85 is the next sequential project and has not started.
- Project 80 — ByteOverlap counts distinct byte values shared by two sorted byte sequences; duplicate runs contribute one shared value each.
- Project 80 includes a reusable C++20 API, demo, CMake build, 16 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow.
- Local verification of the fetched source snapshot used GNU C++ 14.2.0, Release mode, and -Wall -Wextra -Wpedantic -Werror: configure/build succeeded, CTest passed 1/1, all 16 checks passed, and the demo printed distinct_common_values=2.
- Hosted verification: GitHub Actions ByteOverlap run #6 (51700897586) succeeded on 2026-12-25. Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed.
- The earlier run #3 failure was a workflow path-quoting issue, corrected in commits 899aef2fd0415f4e5c235928c24bc0fdd65f17be and e0b2cdb74262628f82263bc63dbed4e3cbf33781 before the successful run.


## Historical roadmap checkpoint — 2026-12-25 (Project 82 complete)

- C++ Projects 1–84 are complete; Python Projects 1–1000 remain not started.
- C++ Project 85 is the next sequential project and has not started.
- Project 82 — ByteLowerBound provides a C++20 lower-bound insertion-index API over sorted byte sequences, including first-duplicate semantics and explicit rejection of unsorted inputs.
- Source, CMake, demo, 17 regression checks, architecture/learning/run documentation, and GitHub Actions workflow are committed.
- Local GNU C++ 14.2.0 Release build succeeded with -Wall -Wextra -Wpedantic -Werror; CTest passed 1/1, the regression executable reported 17 checks passed, and the demo printed lower_bound_index=3.
- Hosted GitHub Actions ByteLowerBound run #1 (51716791521) succeeded on 2026-12-25: Release configuration, strict-warning build, CTest regression suite, demonstration, and job completion all passed.
- Projects 82, 83, and 84 are complete after their documented local and hosted verification; Project 85 has not started.


## Historical roadmap checkpoint — 2026-12-25 (Project 84 complete)

- C++ Projects 1–84 are complete in order; Python Projects 1–1000 remain not started.
- Project 83 — ByteUpperBound completed after local verification and successful GitHub Actions run #2 (51730979577).
- Project 84 — ByteEqualRange returns the half-open index range containing every occurrence of a target in sorted bytes, using lower_bound and upper_bound after validating sorted order.
- Project 84 includes its C++20 API, implementation, demo, CMake build, 20 always-active regression checks, architecture/learning/run documentation, and GitHub Actions workflow.
- Local verification of the fetched source/test snapshot used GNU C++ 14.2.0 and CMake 3.31.6 in Release mode: strict-warning build succeeded, CTest passed 1/1, all 20 checks passed, and the demo printed equal_range=[1, 4) count=3.
- Hosted GitHub Actions ByteEqualRange run #2 (51738281233) succeeded on 2026-12-25: Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed.
- Project 85 — ByteBinarySearch is complete. Its C++20 source, CMake build, demo, 19 regression checks, architecture/learning/run guide, and GitHub Actions workflow are committed. Local GNU C++ 14.2.0 Release configuration/build succeeded with strict warnings; CTest passed 1/1, the regression executable reported 19 checks passed, and the demo printed `found=true index=1`. GitHub Actions run #1 (`51746738300`) succeeded on 2026-12-25, including Release configuration, strict-warning build, regression tests, demonstration, and job completion.


## Completed project: C++ Project 85 — ByteBinarySearch

ByteBinarySearch returns the first index of a target byte in a sorted sequence, or an empty optional when absent. It uses checked sorted-input validation and `std::lower_bound`, handles duplicates by returning the first match, and exposes a C++20 `std::span<const std::uint8_t>` API. It includes a demo, CMake build, 19 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow.

### Verification record

Local GNU C++ 14.2.0 Release configure/build succeeded with `-Wall -Wextra -Wpedantic -Werror`; CTest passed 1/1, all 19 regression checks passed, and the demo printed `found=true index=1`. GitHub Actions ByteBinarySearch run #1 (run ID `51746738300`, head commit `9a00995acddd14bf11e0e2aaed03a96c3787fa7e`) succeeded on 2026-12-25: Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed. Project 85 is complete; Project 86 has not started.

- [C++ Project 85 — ByteBinarySearch](cpp/project%2085/)


## Historical roadmap checkpoint — 2026-12-25 (Project 85 complete)

- C++ Projects 1–85 remain complete in order; Python Projects 1–1000 remain not started.
- Project 85 — ByteBinarySearch is complete. It returns the first index of a target byte in a sorted byte sequence, or an empty optional when absent; duplicate runs return their first index.
- Project 85 source, CMake, demo, 19 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow are committed.
- Local verification: GNU C++ 14.2.0, CMake Release, strict warnings `-Wall -Wextra -Wpedantic -Werror`; configure/build succeeded, CTest 1/1 passed, regression executable 19 checks passed, and demo output was `found=true index=1`.
- Hosted GitHub Actions ByteBinarySearch run #1 (`51746738300`) succeeded on 2026-12-25: Release configuration, strict-warning build, regression tests, demonstration, and job completion passed. Project 86 — ByteMultiSearch is complete; implementation, 20 local regression checks, documentation, and workflow are committed. Hosted GitHub Actions run #1 (51754991353) succeeded.


## Historical roadmap checkpoint — 2026-12-25 (Project 86 active)

- C++ Projects 1–85 are complete in order; Python Projects 1–1000 have not started.
- C++ Project 86 — ByteMultiSearch is complete. It batch-searches arbitrary-order byte queries in one sorted byte sequence, preserves query order, and returns the first matching index or an empty optional.
- Project 86 source, CMake build, demo, 20 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click run guide, and GitHub Actions workflow are committed.
- Local verification: GNU C++ 14.2.0, CMake Release, strict warnings; configure/build succeeded, CTest 1/1 passed, 20 regression checks passed, and the demo output was verified.
- Hosted GitHub Actions ByteMultiSearch run #1 (51754991353) succeeded on 2026-12-25: Release configuration, strict-warning build, CTest 1/1, demonstration, and job completion passed. Project 87 has not started.


## Historical roadmap checkpoint — 2026-12-25 (Project 86 complete)

- C++ Projects 1–86 are complete in order; Python Projects 1–1000 have not started.
- C++ Project 86 — ByteMultiSearch searches multiple arbitrary-order byte queries in one sorted byte sequence. It sorts query indices, sweeps the stored sequence once, preserves caller query order, and returns first-match optional indices.
- Project 86 source, public API, demo, CMake, 20 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click Windows/Linux/macOS run guide, and GitHub Actions workflow are committed.
- Local verification: GNU C++ 14.2.0, CMake Release, strict warnings -Wall -Wextra -Wpedantic -Werror; configure/build succeeded, CTest 1/1 passed, the regression executable reported 20 checks passed, and demo output was verified.
- Hosted verification: GitHub Actions ByteMultiSearch run #1 (51754991353) succeeded on 2026-12-25. Release configure, strict-warning compilation, CTest 1/1, demo, and job completion passed. Project 87 is active; Project 88 has not started.


## Historical roadmap checkpoint — 2026-12-25 (Project 87 active)

- C++ Projects 1–86 are complete in order; Python Projects 1–1000 have not started.
- C++ Project 86 — ByteMultiSearch is complete. Local GNU C++ 14.2.0 Release build, strict-warning compilation, CTest 1/1, 20 regression checks, demonstration, and GitHub Actions run #1 (51754991353) succeeded.
- C++ Project 87 — ByteIndexMap is active. Its C++20 fixed 256-entry direct-address index records each byte's first position, last position, and frequency in one pass.
- Project 87 source, public API, demo, CMake, 27 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click platform run guide, and GitHub Actions workflow are committed. Local GNU C++ 14.2.0 Release build and strict-warning compilation succeeded; CTest 1/1 passed, 27 checks passed, and demo output was verified.
- Hosted GitHub Actions ByteIndexMap run is pending. Project 88 has not started.


## Historical roadmap checkpoint — 2026-12-25 (Project 87 complete)

- C++ Projects 1–87 are complete in order; Python Projects 1–1000 have not started.
- C++ Project 87 — ByteIndexMap builds a fixed 256-entry direct-address index recording each byte's first position, last position, and frequency in one pass.
- Project 87 source, public API, demo, CMake, 27 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click platform run guide, and GitHub Actions workflow are committed.
- Local verification: GNU C++ 14.2.0 Release configuration/build with strict warnings succeeded; CTest passed 1/1, the regression executable reported 27 checks passed, and demonstration output was verified.
- Hosted verification: GitHub Actions ByteIndexMap run #2 (51755296589, associated with commit 367c9a2fc5d3f2526e118d69eb7754b396cb50a3) succeeded on 2026-12-25. Checkout, Release configuration, strict-warning build, regression tests, demonstration, and job completion all passed.
- C++ Project 88 is the next sequential project and has not started. Python Projects 1–1000 remain not started.


## Historical roadmap checkpoint — 2026-12-25 (Project 88 active)

- C++ Projects 1–87 are complete in order; Python Projects 1–1000 have not started.
- C++ Project 88 — BytePositions builds an occurrence index with 256 direct-address buckets. Each bucket contains the ascending positions of one byte value in the input.
- Project 88 includes a C++20 reusable API, demonstration, CMake build, 15 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click Windows/Linux/macOS run guide, and GitHub Actions workflow.
- Local verification: GNU C++ 14.2.0 and CMake 3.31.6 Release configuration/build succeeded with -Wall -Wextra -Wpedantic -Werror; CTest passed 1/1, the regression executable reported 15 checks passed, and demonstration output matched the documented positions.
- Hosted GitHub Actions verification is pending. Project 88 remains active; Project 89 has not started.


## Historical roadmap checkpoint — 2026-12-25 (Project 88 complete)

- C++ Projects 1–88 are complete in order; Python Projects 1–1000 have not started.
- C++ Project 88 — BytePositions builds a 256-bucket direct-address index containing every ascending occurrence position for each byte value.
- Project 88 source, reusable C++20 API, demo, CMake, 15 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click Windows/Linux/macOS run guide, and GitHub Actions workflow are committed.
- Local verification: GNU C++ 14.2.0, CMake 3.31.6 Release, strict warnings -Wall -Wextra -Wpedantic -Werror; configure/build succeeded, CTest passed 1/1, the regression executable reported 15 checks passed, and demo output matched the documented positions.
- Hosted verification: GitHub Actions BytePositions run #3 (51769830218, head commit 115d1a0b8b5d8330d8b57f391473614797f6bd33) succeeded on 2026-12-25. Release configuration, strict-warning build, regression tests, demonstration, and job completion passed. Two earlier workflow attempts exposed and corrected a test-macro escaping issue and a demo executable path-quoting issue.
- C++ Project 89 is the next sequential project and has not started. Python Projects 1–1000 remain not started.


## Historical roadmap checkpoint — 2026-12-25 (Project 89 active)

- C++ Projects 1–88 are complete in order; Python Projects 1–1000 have not started.
- C++ Project 89 — BytePositionSelect builds a 256-bucket occurrence-position index and returns the original zero-based position of a requested zero-based occurrence of a byte, or an empty optional when absent.
- Project 89 source, public API, demonstration, CMake build, 15 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux run guide, and GitHub Actions workflow are committed.
- Local verification: GNU C++ 14.2.0, CMake Release, strict warnings -Wall -Wextra -Wpedantic -Werror. An initial build caught a range-loop structured-binding copy warning; after correcting it to a const-reference binding, the build succeeded, CTest passed 1/1, all 15 checks passed, and demo output matched the documented positions. This used a reconstructed copy of the committed source snapshot; a fresh clone was unavailable because github.com DNS resolution failed.
- Hosted verification: BytePositionSelect GitHub Actions run #4 (51777281252) was in progress after checkout and Release configuration; strict-warning compilation and subsequent steps had not yet completed at the time of this update. Project 89 remains active; Project 90 has not started.


## Historical roadmap checkpoint — 2026-12-25 (Project 89 complete)

- C++ Projects 1–89 are complete in order; Python Projects 1–1000 have not started.
- C++ Project 89 — BytePositionSelect builds a 256-bucket occurrence-position index and returns the original zero-based position of a requested zero-based occurrence of a byte, or an empty optional when absent.
- Project 89 source, public API, demonstration, CMake build, 15 always-active regression checks, architecture, beginner-to-advanced explanation, click-by-click Windows/macOS/Linux run guide, and GitHub Actions workflow are committed.
- Local verification: GNU C++ 14.2.0, CMake Release, strict warnings -Wall -Wextra -Wpedantic -Werror. An initial build caught a range-loop structured-binding copy warning; after correcting it to a const-reference binding, the build succeeded, CTest passed 1/1, all 15 checks passed, and demo output matched the documented positions. This used a reconstructed copy of the committed source snapshot; a fresh clone was unavailable because github.com DNS resolution failed.
- Hosted verification: GitHub Actions BytePositionSelect run #4 (51777281252, head commit d33f3b0cf04344557ad7ae4850c12c22446b9952) completed successfully on 2026-12-25. Release configuration, strict-warning compilation, regression tests, demonstration, and job completion all passed.
- C++ Project 90 is the next sequential project and has not started. Python Projects 1–1000 remain not started.
