# campello_weights

Reads the weights of machine learning models from **safetensors** and **GGUF** files. C++20, no dependencies.

It gives each tensor's name, type, shape and bytes, and doesn't know what a model is: libraries that do, such as
[campello_llm](https://github.com/rusoleal/campello_llm), build on it. Models in ONNX or TFLite files don't need it,
[campello_nn](https://github.com/rusoleal/campello_nn) imports those itself.

```cpp
#include <campello_weights/safetensors_reader.hpp>
using namespace systems::leal::campello_weights;

auto file = loadSafetensorsFromFile("model.safetensors");
for (const TensorInfo &t : file->tensors())
    std::cout << t.name << ": " << t.byteLength << " bytes\n";
const TensorInfo *w = file->find("encoder.weight"); // nullptr if there's none
```

| Header | |
|---|---|
| `weights_file.hpp` | `WeightsFile`, `TensorInfo`, `WeightDType`: what both formats have in common |
| `safetensors_reader.hpp` | `loadSafetensorsFromFile()` / `FromMemory()` |
| `gguf_reader.hpp` | `loadGgufFromFile()` (memory-mapped) / `FromMemory()`, metadata, and `loadGgufInfoFromFile()`, which skips the tensors |
| `dequantize.hpp` | `dequantizeGgufTensorToFloat32()`: F16, BF16, Q4_0, Q4_1, Q5_0, Q5_1, Q8_0, Q8_1, Q2_K to Q8_K |
| `json.hpp` | A small JSON parser, for `config.json` and the like |

`TensorInfo::data` points into the file object: keep that alive while you use it. GGUF's IQ types aren't supported.

## Use it

```cmake
include(FetchContent)
FetchContent_Declare(campello_weights
    GIT_REPOSITORY https://github.com/rusoleal/campello_weights.git
    GIT_TAG main) # pin a release tag once there is one
FetchContent_MakeAvailable(campello_weights)
target_link_libraries(app campello_weights::campello_weights)
```

## Tests

```bash
cmake -B build -DBUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## License

MIT
