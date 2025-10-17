# How to Build and Test the BestMoveEngine

## 🔨 **Building the Project**

### Step 1: Create Build Directory
```bash
mkdir -p build
cd build
```

### Step 2: Configure with CMake
```bash
cmake ..
```

### Step 3: Build the Project
```bash
make -j$(nproc)  # Linux/Mac
# OR
cmake --build . --parallel  # Cross-platform
```

## 🧪 **Running Tests**

### Option 1: Run All Tests
```bash
ctest --output-on-failure
```

### Option 2: Run Specific BestMoveEngine Tests
```bash
./test/game/CardParserTest --gtest_filter="BestMoveEngine*"
```

### Option 3: Run Tests with Verbose Output
```bash
./test/game/CardParserTest --gtest_filter="BestMoveEngine*" --gtest_output=xml:results.xml
```

## 🎮 **Running the Example Program**

First, let's create a simple executable for the example: