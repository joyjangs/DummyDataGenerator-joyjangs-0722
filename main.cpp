#include <fstream>
#include <iostream>
#include <optional>
#include <random>
#include <string>
#include <vector>

#define NOMINMAX
#include <Windows.h>

#include "Person.h"
#include "PersonGenerator.h"

namespace
{
    struct Options
    {
        int count = 10;
        std::optional<unsigned int> seed;
        std::string outputPath = "people.json";
    };

    // 실패 시 std::nullopt을 반환하고 오류 메시지를 std::cerr에 출력한다.
    std::optional<Options> ParseArgs(int argc, char* argv[])
    {
        Options options;

        for (int i = 1; i < argc; ++i)
        {
            const std::string arg = argv[i];

            auto requireValue = [&](const std::string& name) -> std::optional<std::string>
            {
                if (i + 1 >= argc)
                {
                    std::cerr << name << " 옵션에는 값이 필요합니다.\n";
                    return std::nullopt;
                }
                return std::string(argv[++i]);
            };

            if (arg == "--count")
            {
                auto value = requireValue(arg);
                if (!value) return std::nullopt;
                try
                {
                    options.count = std::stoi(*value);
                }
                catch (const std::exception&)
                {
                    std::cerr << "--count 값이 올바른 정수가 아닙니다: " << *value << "\n";
                    return std::nullopt;
                }
                if (options.count < 0)
                {
                    std::cerr << "--count 값은 0 이상이어야 합니다.\n";
                    return std::nullopt;
                }
            }
            else if (arg == "--seed")
            {
                auto value = requireValue(arg);
                if (!value) return std::nullopt;
                try
                {
                    options.seed = static_cast<unsigned int>(std::stoul(*value));
                }
                catch (const std::exception&)
                {
                    std::cerr << "--seed 값이 올바른 정수가 아닙니다: " << *value << "\n";
                    return std::nullopt;
                }
            }
            else if (arg == "--output")
            {
                auto value = requireValue(arg);
                if (!value) return std::nullopt;
                options.outputPath = *value;
            }
            else
            {
                std::cerr << "알 수 없는 옵션입니다: " << arg << "\n";
                return std::nullopt;
            }
        }

        return options;
    }

    void PrintUsage()
    {
        std::cout << "사용법: DummyDataGenerator.exe [--count N] [--seed N] [--output path]\n";
    }

    void PrintPerson(const Person& person)
    {
        std::cout << "id: " << person.id
                   << ", name: " << person.name
                   << ", age: " << person.age
                   << ", email: " << person.email << "\n";
    }

    bool SaveAsJsonArray(const std::string& path, const std::vector<Person>& people)
    {
        std::ofstream file(path, std::ios::binary);
        if (!file)
        {
            std::cerr << "파일을 열 수 없습니다: " << path << "\n";
            return false;
        }

        file << "[";
        for (size_t i = 0; i < people.size(); ++i)
        {
            if (i > 0) file << ",";
            file << people[i].ToJson();
        }
        file << "]";

        return true;
    }
}

int main(int argc, char* argv[])
{
    // 콘솔 입출력 코드페이지를 UTF-8로 맞춰 한글이 깨지지 않도록 한다.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const std::optional<Options> parsed = ParseArgs(argc, argv);
    if (!parsed)
    {
        PrintUsage();
        return 1;
    }
    const Options& options = *parsed;

    std::mt19937 rng(options.seed ? *options.seed : std::random_device{}());

    std::vector<Person> people;
    people.reserve(options.count);
    for (int id = 1; id <= options.count; ++id)
    {
        people.push_back(GeneratePerson(id, rng));
    }

    for (const Person& person : people)
    {
        PrintPerson(person);
    }

    if (!SaveAsJsonArray(options.outputPath, people))
    {
        return 1;
    }

    std::cout << people.size() << "건 생성 완료. 저장 경로: " << options.outputPath << "\n";
    return 0;
}
