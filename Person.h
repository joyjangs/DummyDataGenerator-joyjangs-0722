#pragma once

#include <string>

// people.json 배열 원소 하나에 대응하는 데이터 모델.
// DataPersistence-joyjangs-0722 프로젝트의 PersonRepository가 그대로 읽을 수 있도록
// 동일한 필드 구성을 사용한다.
struct Person
{
    int id = 0;
    std::string name;
    int age = 0;
    std::string email;

    std::string ToJson() const;
};
