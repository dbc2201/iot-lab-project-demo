# Solutions Directory

This directory contains complete implementations for instructor reference.

## Contents

| File | Corresponding Student File |
|------|---------------------------|
| `SensorValidator.cpp.solution` | `lib/SensorValidator/SensorValidator.cpp` |
| `ComfortAnalyzer.cpp.solution` | `lib/ComfortAnalyzer/ComfortAnalyzer.cpp` |

## Usage

### To restore working implementations (make tests pass):

```bash
# From project root
cp solutions/SensorValidator.cpp.solution lib/SensorValidator/SensorValidator.cpp
cp solutions/ComfortAnalyzer.cpp.solution lib/ComfortAnalyzer/ComfortAnalyzer.cpp

# Rebuild and test
cmake --build --preset=debug
ctest --preset=debug
```

### To reset to stub implementations (make tests fail):

The stub implementations are tracked in git. To reset:

```bash
git checkout lib/SensorValidator/SensorValidator.cpp
git checkout lib/ComfortAnalyzer/ComfortAnalyzer.cpp
```

## Note for Instructors

The student files (`lib/*/` directory) contain stub implementations with:
- TODO comments explaining what needs to be implemented
- Detailed hints about the expected logic
- Reference tables for threshold values

Students should run tests first to see them fail (TDD Red phase), then implement the logic to make them pass (Green phase).
