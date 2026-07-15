#pragma once

#include <random>

#include "Person.h"

// 시드 기반 PRNG로부터 더미 Person 레코드를 하나씩 생성한다.
// 같은 시드를 사용하는 std::mt19937을 넘기면 항상 같은 순서의 값이 나온다.
Person GeneratePerson(int id, std::mt19937& rng);
