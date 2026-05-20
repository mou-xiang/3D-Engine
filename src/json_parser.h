#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <variant>
#include <stdexcept>
#include <cctype>
#include <cstdlib>

struct JsonValue;

using JsonNull = std::nullptr_t;
using JsonObject = std::unordered_map<std::string, JsonValue>;
using JsonArray = std::vector<JsonValue>;

struct JsonValue {
    std::variant<JsonNull, bool, double, std::string, JsonArray, JsonObject> data;

    JsonValue() : data(nullptr) {}
    JsonValue(bool v) : data(v) {}
    JsonValue(double v) : data(v) {}
    JsonValue(int v) : data(static_cast<double>(v)) {}
    JsonValue(std::string v) : data(std::move(v)) {}
    JsonValue(JsonArray v) : data(std::move(v)) {}
    JsonValue(JsonObject v) : data(std::move(v)) {}

    const JsonValue& operator[](const char* key) const {
        return std::get<JsonObject>(data).at(key);
    }
    const JsonValue& operator[](size_t i) const {
        return std::get<JsonArray>(data)[i];
    }
    size_t size() const {
        if (auto* a = std::get_if<JsonArray>(&data)) return a->size();
        return 0;
    }

    double asDouble() const { return std::get<double>(data); }
    std::string asString() const { return std::get<std::string>(data); }

    bool isObject() const { return std::holds_alternative<JsonObject>(data); }
    bool isArray() const { return std::holds_alternative<JsonArray>(data); }
};

class JsonParser {
public:
    explicit JsonParser(const std::string& src) : s(src), i(0) {}

    JsonValue parse() {
        skipWS();
        JsonValue v = parseValue();
        skipWS();
        if (i < s.size()) error("unexpected trailing content");
        return v;
    }

private:
    const std::string& s;
    size_t i;

    void error(const char* msg) {
        int line = 1;
        for (size_t k = 0; k < i; ++k)
            if (s[k] == '\n') ++line;
        throw std::runtime_error(std::string("JSON parse error at line ")
                                 + std::to_string(line) + ": " + msg);
    }

    char peek() { return i < s.size() ? s[i] : '\0'; }
    char next() { return i < s.size() ? s[i++] : '\0'; }

    void skipWS() {
        while (i < s.size()) {
            char c = s[i];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') { ++i; continue; }
            if (c == '/' && i+1 < s.size() && s[i+1] == '/') {
                while (i < s.size() && s[i] != '\n') ++i;
                continue;
            }
            break;
        }
    }

    JsonValue parseValue() {
        char c = peek();
        if (c == '{') return parseObject();
        if (c == '[') return parseArray();
        if (c == '"') return parseString();
        if (c == '-' || c == '.' || std::isdigit(c)) return parseNumber();
        if (s.compare(i, 4, "true") == 0) { i += 4; return JsonValue(true); }
        if (s.compare(i, 5, "false") == 0) { i += 5; return JsonValue(false); }
        if (s.compare(i, 4, "null") == 0) { i += 4; return JsonValue(); }
        error("unexpected character");
        return JsonValue();
    }

    JsonValue parseObject() {
        next(); // '{'
        JsonObject obj;
        skipWS();
        if (peek() == '}') { next(); return JsonValue(std::move(obj)); }
        while (true) {
            skipWS();
            std::string key = parseString().asString();
            skipWS();
            if (next() != ':') error("expected ':'");
            skipWS();
            obj[key] = parseValue();
            skipWS();
            char c = next();
            if (c == '}') break;
            if (c != ',') error("expected ',' or '}'");
        }
        return JsonValue(std::move(obj));
    }

    JsonValue parseArray() {
        next(); // '['
        JsonArray arr;
        skipWS();
        if (peek() == ']') { next(); return JsonValue(std::move(arr)); }
        while (true) {
            skipWS();
            arr.push_back(parseValue());
            skipWS();
            char c = next();
            if (c == ']') break;
            if (c != ',') error("expected ',' or ']'");
        }
        return JsonValue(std::move(arr));
    }

    JsonValue parseString() {
        next(); // '"'
        std::string str;
        while (peek() != '"') {
            if (peek() == '\\') { next(); str += next(); }
            else str += next();
        }
        next(); // '"'
        return JsonValue(std::move(str));
    }

    JsonValue parseNumber() {
        size_t start = i;
        if (peek() == '-') next();
        while (std::isdigit(peek())) next();
        if (peek() == '.') { next(); while (std::isdigit(peek())) next(); }
        if (peek() == 'e' || peek() == 'E') {
            next();
            if (peek() == '+' || peek() == '-') next();
            while (std::isdigit(peek())) next();
        }
        return JsonValue(std::strtod(s.c_str() + start, nullptr));
    }
};

inline JsonValue ParseJson(const std::string& src) {
    return JsonParser(src).parse();
}
