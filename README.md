# DummyDataGenerator

[`DataPersistence-joyjangs-0722`](https://github.com/joyjangs/DataPersistence-joyjangs-0722) 프로젝트의 `Person` 레코드(`id`, `name`, `age`, `email`)와 동일한 스키마의 더미 데이터를 대량으로 생성하는 C++20 콘솔 PoC입니다. 생성 결과는 `PersonRepository::Load()`가 그대로 읽을 수 있는 JSON 배열 형태로 저장됩니다.

## 빌드 방법

Visual Studio 2022(v145 툴셋)로 `DummyDataGenerator.slnx`를 열어 Debug/Release, x64/Win32 구성 중 하나로 빌드하거나, MSBuild로 직접 빌드할 수 있습니다.

```
MSBuild DummyDataGenerator.vcxproj /p:Configuration=Debug /p:Platform=x64
```

빌드 산출물은 `x64/Debug/DummyDataGenerator.exe`(구성에 따라 경로가 달라짐)에 생성됩니다.

## 사용 방법

```
DummyDataGenerator.exe [--count N] [--seed N] [--output path]
```

| 옵션        | 설명                                              | 기본값          |
|-------------|---------------------------------------------------|-----------------|
| `--count`   | 생성할 레코드 건수 (0 이상의 정수)                 | `10`            |
| `--seed`    | 난수 시드. 지정하면 항상 같은 데이터가 재현됨      | 미지정 시 매번 랜덤 |
| `--output`  | 결과를 저장할 JSON 파일 경로                       | `people.json`   |

실행하면 생성된 각 레코드를 콘솔에 `id / name / age / email` 형태로 출력하고, 지정한 경로에 JSON 배열 파일로 저장합니다.

### 실행 예시

```
DummyDataGenerator.exe --count 5 --seed 1 --output people.json
```

```
id: 1, name: 정다은, age: 65, email: user1@outlook.com
id: 2, name: 김서연, age: 28, email: user2@outlook.com
id: 3, name: 이도윤, age: 9, email: user3@naver.com
id: 4, name: 이시우, age: 32, email: user4@kakao.com
id: 5, name: 최다은, age: 49, email: user5@outlook.com
5건 생성 완료. 저장 경로: people.json
```

생성된 `people.json`을 `DataPersistence` 프로젝트의 데이터 파일 자리에 놓으면, 해당 프로젝트를 실행해 "2. Read All" 메뉴로 위 레코드들을 그대로 읽어올 수 있습니다.

### 잘못된 입력 처리

`--count`/`--seed`에 정수가 아닌 값을 주거나 정의되지 않은 옵션을 넘기면 오류 메시지와 사용법을 출력하고 종료 코드 `1`로 종료합니다.

## 구현 내용

| 파일 | 역할 |
|------|------|
| `Person.h` / `Person.cpp` | `id/name/age/email` 필드를 갖는 데이터 모델과 `ToJson()` 직렬화(문자열 이스케이프 포함). 참고 프로젝트의 `Person` 스키마와 동일하게 맞춰 `people.json` 파일을 그대로 상호 호환시킴 |
| `DataPools.h` | 더미 값 후보 풀(성/이름 조합, 이메일 도메인, 나이 범위) 정의 |
| `PersonGenerator.h` / `PersonGenerator.cpp` | `GeneratePerson(id, rng)` — 시드 기반 `std::mt19937`을 받아 이름/나이/이메일을 뽑아 `Person` 한 건을 생성. 같은 시드를 주면 항상 같은 순서의 데이터가 나옴(재현성) |
| `main.cpp` | 명령줄 인자 파싱(`--count`/`--seed`/`--output`), N건 생성 루프, 콘솔 출력, JSON 배열 파일 저장을 담당하는 진입점 |

### 데이터 생성 규칙

- **이름**: 성 10종 × 이름 12종 조합의 한글 이름 풀에서 무작위 조합
- **나이**: 1 ~ 90 범위의 균등분포 정수
- **이메일**: 이름은 한글이라 로마자 변환 없이, `user{id}@{무작위 도메인}` 형태로 생성 (도메인: gmail.com, naver.com, daum.net, kakao.com, outlook.com)
- **id**: 1부터 순차 증가하는 정수로, 실행마다 유일성이 보장됨

### 인코딩 관련 참고

소스 파일이 BOM 없는 UTF-8이라 MSVC가 한글 문자열 리터럴을 시스템 코드페이지로 오인해 컴파일 오류가 나는 문제가 있어, `.vcxproj`의 모든 구성(`Debug`/`Release` × `x64`/`Win32`)에 `/utf-8` 컴파일 옵션을 추가했습니다. 콘솔 출력 시 한글이 깨지지 않도록 `main.cpp`에서 `SetConsoleOutputCP(CP_UTF8)` / `SetConsoleCP(CP_UTF8)`도 설정합니다.
