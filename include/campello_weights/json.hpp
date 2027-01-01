#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace systems::leal::campello_weights::json
{

    /**
     * @brief Minimal JSON parser: safetensors headers, and the `config.json` and
     * `tokenizer.json` files that come with a model. Every read is bounds-checked.
     */
    enum class JsonType
    {
        Null,
        Bool,
        Number,
        String,
        Array,
        Object,
    };

    class JsonValue
    {
    public:
        JsonType type = JsonType::Null;
        bool boolValue = false;
        double numberValue = 0.0;
        std::string stringValue;
        std::vector<JsonValue> arrayValue;
        std::vector<std::pair<std::string, JsonValue>> objectValue;

        /**
         * @brief Looks up `key` in `objectValue` (only valid when `type == Object`).
         * @return The value, or `nullptr` if `type != Object` or `key` isn't present.
         */
        const JsonValue *find(const std::string &key) const;
    };

    /**
     * @brief Parses `size` bytes of UTF-8 JSON text starting at `data`.
     * @throws std::runtime_error on any malformed input (every read is bounds-checked).
     */
    JsonValue parseJson(const char *data, std::size_t size);

} // namespace systems::leal::campello_weights::json
