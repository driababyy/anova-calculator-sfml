## ANOVA Calculator with SFML

A C++ GUI application for performing Analysis of Variance (ANOVA) calculations using SFML graphics library.

### Features

- **Interactive GUI**: User-friendly interface built with SFML
- **Dynamic Groups**: Add multiple groups of data
- **Comprehensive Statistics**: Calculates F-statistic, p-value, and various sum of squares
- **Real-time Results**: View results immediately after calculation
- **Input Validation**: Handles invalid inputs gracefully

### Prerequisites

- C++17 or later
- CMake 3.16+
- SFML 2.5+
- A C++ compiler (GCC, Clang, MSVC)

### Installation

#### macOS
```bash
brew install sfml cmake
```

#### Ubuntu/Debian
```bash
sudo apt-get install libsfml-dev cmake build-essential
```

#### Windows
Download SFML from [sfml-dev.org](https://www.sfml-dev.org/download.php) and CMake from cmake.org

### Building

1. Clone the repository
```bash
git clone https://github.com/driababyy/anova-calculator-sfml.git
cd anova-calculator-sfml
```

2. Create a build directory
```bash
mkdir build
cd build
```

3. Configure and build
```bash
cmake ..
make
```

4. Run the application
```bash
./anova-calculator
```

### Usage

1. **Add Groups**: Click "Add Group" to add a new data group
2. **Enter Data**: Type comma-separated values for each group (e.g., `10.5, 12.3, 11.8`)
3. **Calculate**: Click "Calculate" to perform the ANOVA analysis
4. **View Results**: Results display on the right side including:
   - Grand Mean
   - F-Statistic
   - P-Value
   - Sum of Squares (Between and Within)
   - Mean Squares
   - Degrees of Freedom
   - Significance indicator

5. **Clear**: Click "Clear" to reset all inputs

### Output Interpretation

- **F-Statistic**: Ratio of between-group variance to within-group variance
- **P-Value**: Probability of observing the F-statistic if groups are identical
  - p < 0.05: Statistically significant (groups differ significantly)
  - p ≥ 0.05: Not statistically significant (no significant difference)
- **Sum of Squares Between (SSB)**: Variance explained by group differences
- **Sum of Squares Within (SSW)**: Variance within groups
- **Degrees of Freedom**: Number of independent comparisons

### Example

Group 1: `10, 12, 14, 16, 18`
Group 2: `20, 22, 24, 26, 28`
Group 3: `15, 17, 19, 21, 23`

This data would show a significant difference (p < 0.05) between groups.

### Project Structure

```
anova-calculator-sfml/
├── CMakeLists.txt          # Build configuration
├── include/
│   ├── anova.h            # ANOVA calculator header
│   └── ui.h               # UI components header
├── src/
│   ├── main.cpp           # Application entry point
│   ├── anova.cpp          # ANOVA calculation implementation
│   └── ui.cpp             # UI implementation
└── README.md              # This file
```

### Technical Details

- **ANOVA Method**: One-way ANOVA
- **P-Value Calculation**: Uses incomplete beta function approximation
- **Data Validation**: Ensures groups have numeric values
- **Error Handling**: Graceful handling of invalid inputs

### Limitations

- One-way ANOVA only (no factorial designs)
- P-value calculation uses approximation (suitable for educational purposes)
- Font support depends on system installation
- Maximum 50 characters per input field

### Future Enhancements

- Two-way ANOVA support
- Post-hoc tests (Tukey, Bonferroni)
- Data visualization with histograms
- File import/export
- More accurate p-value calculation using statistical libraries
- Save results to CSV

### License

MIT License

### Author

Created with C++ and SFML

### Troubleshooting

**Problem**: Application won't start
- Solution: Ensure SFML is properly installed and linked

**Problem**: Font not displaying
- Solution: The app will work with default fonts, some labels may appear empty but functionality remains

**Problem**: Build fails with SFML not found
- Solution: Install SFML development files or specify SFML path in CMake: `cmake -DSFML_DIR=/path/to/sfml ..`

### Contributing

Feel free to submit issues and enhancement requests!