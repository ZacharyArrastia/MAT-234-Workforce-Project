# Data Dictionary — Loaded Die Auditor

## Dataset

- `raw/trials.csv`: Arduino-style serial output containing the CSV header, three diagnostic messages, and 600 trial records.
- `clean/trials_clean.csv`: Cleaned dataset used for the chi-square goodness-of-fit tests.

The dataset contains 300 rolls for the unweighted die (die 1) and 300 rolls for the weighted die (die 2).

## Column Definitions

| Column | Description | Units / format |
|---|---|---|
| `roll` | Sequential roll number, from 1 to 600. | Integer (count) |
| `die` | Die identifier: 1 = unweighted, 2 = weighted. | Integer (category) |
| `face` | Top face identified by matching the color reading to a calibrated reference. | Integer (1–6) |
| `dist` | Euclidean distance between the normalized RGB reading and the closest calibrated reference, multiplied by 1,000. Smaller values indicate closer matches. | Dimensionless, 1 decimal place |
| `r` | Red-channel fraction of the total RGB reading. | Dimensionless fraction, 3 decimal places |
| `g` | Green-channel fraction of the total RGB reading. | Dimensionless fraction, 3 decimal places |
| `b` | Blue-channel fraction of the total RGB reading. | Dimensionless fraction, 3 decimal places |
| `clear` | Average clear-channel reading from three sensor samples, truncated to an integer by the Arduino code. | Raw sensor counts (integer) |

The normalized RGB fractions sum to approximately 1, subject to rounding. The `face` column is the classified outcome, not a separate manually verified observation.

## Data Cleaning

**Data Cleaning:** The raw CSV file contained three non-data lines: an Arduino startup instruction message and two messages indicating which die was selected. These lines were removed because they were not trial observations and would interfere with CSV parsing and statistical analysis. All 600 trial records and the original column headers were preserved. No numerical values were modified, and no individual rolls were excluded.
