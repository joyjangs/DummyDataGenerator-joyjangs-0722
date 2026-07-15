#pragma once

#include <array>
#include <string_view>

// 더미 Person 레코드를 생성할 때 사용하는 후보 데이터 풀.
namespace DataPools
{
    inline constexpr std::array<std::string_view, 10> kSurnames = {
        "김", "이", "박", "최", "정", "강", "조", "윤", "장", "임"
    };

    inline constexpr std::array<std::string_view, 12> kGivenNames = {
        "민준", "서연", "도윤", "하은", "시우", "지우",
        "예준", "수아", "지호", "채원", "은우", "다은"
    };

    inline constexpr std::array<std::string_view, 5> kEmailDomains = {
        "gmail.com", "naver.com", "daum.net", "kakao.com", "outlook.com"
    };

    inline constexpr int kMinAge = 1;
    inline constexpr int kMaxAge = 90;
}
