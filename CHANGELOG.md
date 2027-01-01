# Changelog

## [0.1.0] - 2027-01-01

First version, with the readers taken out of campello_llm 0.3.0:
- safetensors and GGUF readers behind one `WeightsFile` interface.
- Decoding of F16, BF16 and GGML's block-quantized types to Float32.
- A small JSON parser, for safetensors headers and the files that come with a model.
