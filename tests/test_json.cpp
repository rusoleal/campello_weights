#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include <campello_weights/json.hpp>

using namespace systems::leal::campello_weights::json;

namespace
{
    JsonValue parse(const std::string &text) { return parseJson(text.data(), text.size()); }
}

TEST(Json, ReadsEveryKindOfValue)
{
    JsonValue v = parse(R"( {"s": "a\n\u00e9", "n": -1.5e2, "t": true, "z": null, "a": [1, {"b": []}]} )");
    ASSERT_EQ(v.type, JsonType::Object);
    EXPECT_EQ(v.find("s")->stringValue, "a\n\xc3\xa9");
    EXPECT_DOUBLE_EQ(v.find("n")->numberValue, -150.0);
    EXPECT_TRUE(v.find("t")->boolValue);
    EXPECT_EQ(v.find("z")->type, JsonType::Null);
    ASSERT_EQ(v.find("a")->arrayValue.size(), 2u);
    EXPECT_EQ(v.find("a")->arrayValue[1].find("b")->type, JsonType::Array);
    EXPECT_EQ(v.find("missing"), nullptr);
}

TEST(Json, ThrowsOnMalformedInput)
{
    for (const char *text : {"", "{", "[1,", "\"abc", "{\"a\" 1}", "tru", "\"\\u12\"", "1 2"})
        EXPECT_THROW(parse(text), std::runtime_error) << text;
}
