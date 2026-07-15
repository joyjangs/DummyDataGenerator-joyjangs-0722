#include "Person.h"

#include <sstream>

namespace
{
    std::string EscapeJson(const std::string& text)
    {
        std::string escaped;
        escaped.reserve(text.size());
        for (char ch : text)
        {
            switch (ch)
            {
                case '"':
                    escaped += "\\\"";
                    break;
                case '\\':
                    escaped += "\\\\";
                    break;
                case '\n':
                    escaped += "\\n";
                    break;
                case '\r':
                    escaped += "\\r";
                    break;
                case '\t':
                    escaped += "\\t";
                    break;
                default:
                    escaped += ch;
                    break;
            }
        }
        return escaped;
    }
}

std::string Person::ToJson() const
{
    std::ostringstream oss;
    oss << "{"
        << "\"id\":" << id << ","
        << "\"name\":\"" << EscapeJson(name) << "\","
        << "\"age\":" << age << ","
        << "\"email\":\"" << EscapeJson(email) << "\""
        << "}";
    return oss.str();
}
