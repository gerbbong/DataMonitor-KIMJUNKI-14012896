#pragma once
#include <string>
#include <map>
#include <vector>
#include <variant>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <cmath>

namespace Json {

struct Value;
using Object = std::map<std::string, Value>;
using Array  = std::vector<Value>;

struct Value {
    std::variant<std::nullptr_t, bool, double, std::string, Array, Object> data;

    Value() : data(nullptr) {}
    Value(std::nullptr_t)        : data(nullptr) {}
    Value(bool v)                : data(v) {}
    Value(int v)                 : data((double)v) {}
    Value(long long v)           : data((double)v) {}
    Value(double v)              : data(v) {}
    Value(const char* v)         : data(std::string(v)) {}
    Value(const std::string& v)  : data(v) {}
    Value(std::string&& v)       : data(std::move(v)) {}
    Value(const Array& v)        : data(v) {}
    Value(Array&& v)             : data(std::move(v)) {}
    Value(const Object& v)       : data(v) {}
    Value(Object&& v)            : data(std::move(v)) {}

    bool isNull()   const { return std::holds_alternative<std::nullptr_t>(data); }
    bool isBool()   const { return std::holds_alternative<bool>(data); }
    bool isNumber() const { return std::holds_alternative<double>(data); }
    bool isString() const { return std::holds_alternative<std::string>(data); }
    bool isArray()  const { return std::holds_alternative<Array>(data); }
    bool isObject() const { return std::holds_alternative<Object>(data); }

    bool               getBool()   const { return std::get<bool>(data); }
    double             getNumber() const { return std::get<double>(data); }
    int                getInt()    const { return (int)std::get<double>(data); }
    const std::string& getString() const { return std::get<std::string>(data); }
    const Array&       getArray()  const { return std::get<Array>(data); }
    Array&             getArray()        { return std::get<Array>(data); }
    const Object&      getObject() const { return std::get<Object>(data); }
    Object&            getObject()       { return std::get<Object>(data); }

    std::string asString(const std::string& def = "") const {
        if (isString()) return getString();
        if (isNumber()) {
            double v = getNumber();
            if (v == (long long)v) return std::to_string((long long)v);
            std::ostringstream oss;
            oss << v;
            return oss.str();
        }
        if (isBool()) return getBool() ? "true" : "false";
        return def;
    }

    int    asInt(int def = 0)       const { return isNumber() ? getInt()    : def; }
    double asDouble(double def = 0) const { return isNumber() ? getNumber() : def; }
    bool   asBool(bool def = false) const { return isBool()   ? getBool()   : def; }

    bool contains(const std::string& key) const {
        return isObject() && getObject().count(key) > 0;
    }

    const Value& operator[](const std::string& key) const {
        static Value null_v;
        if (!isObject()) return null_v;
        auto it = getObject().find(key);
        return (it != getObject().end()) ? it->second : null_v;
    }
    Value& operator[](const std::string& key) { return getObject()[key]; }

    size_t size() const {
        if (isArray())  return getArray().size();
        if (isObject()) return getObject().size();
        return 0;
    }
    void push_back(Value v) { getArray().push_back(std::move(v)); }
};

namespace detail {

class Parser {
    const std::string& src;
    size_t pos = 0;

    void skipWS() {
        while (pos < src.size() && std::isspace((unsigned char)src[pos])) ++pos;
    }
    char peek() { skipWS(); return pos < src.size() ? src[pos] : '\0'; }

    std::string parseString() {
        ++pos; // skip "
        std::string r;
        while (pos < src.size() && src[pos] != '"') {
            if (src[pos] == '\\' && pos + 1 < src.size()) {
                ++pos;
                switch (src[pos]) {
                    case '"': r += '"';  break; case '\\': r += '\\'; break;
                    case '/': r += '/';  break; case 'n':  r += '\n'; break;
                    case 'r': r += '\r'; break; case 't':  r += '\t'; break;
                    case 'u': {
                        if (pos + 4 < src.size()) {
                            int cp = std::stoi(src.substr(pos+1,4), nullptr, 16);
                            if      (cp < 0x80)  { r += (char)cp; }
                            else if (cp < 0x800) { r += (char)(0xC0|(cp>>6)); r += (char)(0x80|(cp&0x3F)); }
                            else                 { r += (char)(0xE0|(cp>>12)); r += (char)(0x80|((cp>>6)&0x3F)); r += (char)(0x80|(cp&0x3F)); }
                            pos += 4;
                        }
                        break;
                    }
                    default: r += src[pos]; break;
                }
            } else { r += src[pos]; }
            ++pos;
        }
        if (pos < src.size()) ++pos;
        return r;
    }

    Value parseNumber() {
        size_t s = pos;
        bool isF = false;
        if (src[pos] == '-') ++pos;
        while (pos < src.size() && std::isdigit((unsigned char)src[pos])) ++pos;
        if (pos < src.size() && src[pos] == '.') { isF=true; ++pos; while(pos<src.size()&&std::isdigit((unsigned char)src[pos]))++pos; }
        if (pos < src.size() && (src[pos]=='e'||src[pos]=='E')) { isF=true; ++pos; if(pos<src.size()&&(src[pos]=='+'||src[pos]=='-'))++pos; while(pos<src.size()&&std::isdigit((unsigned char)src[pos]))++pos; }
        (void)isF;
        return Value(std::stod(src.substr(s, pos - s)));
    }

    Value parseValue() {
        char c = peek();
        if (c == '"') return Value(parseString());
        if (c == '{') {
            ++pos; Object o; skipWS();
            if (peek()=='}'){++pos;return Value(o);}
            while(true){skipWS();std::string k=parseString();skipWS();++pos;o[k]=parseValue();skipWS();if(peek()==','){++pos;continue;}if(peek()=='}'){++pos;break;}}
            return Value(std::move(o));
        }
        if (c == '[') {
            ++pos; Array a; skipWS();
            if (peek()==']'){++pos;return Value(a);}
            while(true){a.push_back(parseValue());skipWS();if(peek()==','){++pos;continue;}if(peek()==']'){++pos;break;}}
            return Value(std::move(a));
        }
        if (c == 't') { pos += 4; return Value(true); }
        if (c == 'f') { pos += 5; return Value(false); }
        if (c == 'n') { pos += 4; return Value(nullptr); }
        if (c == '-' || std::isdigit((unsigned char)c)) return parseNumber();
        throw std::runtime_error(std::string("JSON parse error near: ") + c);
    }
public:
    Parser(const std::string& s) : src(s) {}
    Value parse() { return parseValue(); }
};

} // namespace detail

inline Value parse(const std::string& str) {
    return detail::Parser(str).parse();
}

class Serializer {
    int indent;

    std::string esc(const std::string& s) {
        std::string r = "\"";
        for (unsigned char c : s) {
            if      (c == '"')  r += "\\\"";
            else if (c == '\\') r += "\\\\";
            else if (c == '\n') r += "\\n";
            else if (c == '\r') r += "\\r";
            else if (c == '\t') r += "\\t";
            else                r += c;
        }
        return r + "\"";
    }

    std::string ser(const Value& v, int d) {
        std::string in(d, ' '), in1(d + indent, ' ');
        if (v.isNull())   return "null";
        if (v.isBool())   return v.getBool() ? "true" : "false";
        if (v.isNumber()) {
            double n = v.getNumber();
            if (n == std::floor(n) && !std::isinf(n)) return std::to_string((long long)n);
            std::ostringstream oss; oss << std::setprecision(15) << n; return oss.str();
        }
        if (v.isString()) return esc(v.getString());
        if (v.isArray()) {
            const auto& a = v.getArray();
            if (a.empty()) return "[]";
            std::string r = "[\n";
            for (size_t i = 0; i < a.size(); ++i)
                r += in1 + ser(a[i], d+indent) + (i+1<a.size()?",":"") + "\n";
            return r + in + "]";
        }
        if (v.isObject()) {
            const auto& o = v.getObject();
            if (o.empty()) return "{}";
            std::string r = "{\n"; size_t i = 0;
            for (const auto& [k, val] : o)
                r += in1 + esc(k) + ": " + ser(val, d+indent) + (++i<o.size()?",":"") + "\n";
            return r + in + "}";
        }
        return "null";
    }
public:
    Serializer(int indent = 2) : indent(indent) {}
    std::string stringify(const Value& v) { return ser(v, 0); }
};

inline std::string stringify(const Value& v, int indent = 2) {
    return Serializer(indent).stringify(v);
}

} // namespace Json
