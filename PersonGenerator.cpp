#include "PersonGenerator.h"

#include <string>

#include "DataPools.h"

namespace
{
    std::string PickName(std::mt19937& rng)
    {
        std::uniform_int_distribution<size_t> surnameDist(0, DataPools::kSurnames.size() - 1);
        std::uniform_int_distribution<size_t> givenNameDist(0, DataPools::kGivenNames.size() - 1);

        std::string name;
        name += DataPools::kSurnames[surnameDist(rng)];
        name += DataPools::kGivenNames[givenNameDist(rng)];
        return name;
    }

    int PickAge(std::mt19937& rng)
    {
        std::uniform_int_distribution<int> ageDist(DataPools::kMinAge, DataPools::kMaxAge);
        return ageDist(rng);
    }

    // 이름은 한글이라 로마자 대응이 없으므로, PoC 단계에서는 id 기반의
    // 단순한 로컬파트("user{id}")에 임의의 도메인을 붙이는 규칙을 사용한다.
    std::string MakeEmail(int id, std::mt19937& rng)
    {
        std::uniform_int_distribution<size_t> domainDist(0, DataPools::kEmailDomains.size() - 1);

        std::string email = "user";
        email += std::to_string(id);
        email += "@";
        email += DataPools::kEmailDomains[domainDist(rng)];
        return email;
    }
}

Person GeneratePerson(int id, std::mt19937& rng)
{
    Person person;
    person.id = id;
    person.name = PickName(rng);
    person.age = PickAge(rng);
    person.email = MakeEmail(id, rng);
    return person;
}
