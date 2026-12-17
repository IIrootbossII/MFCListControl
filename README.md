
# ListControl

C++와 MFC를 기반으로 구현한 Windows용 CSV 데이터 조회 및 편집 프로그램입니다.

CSV 파일을 불러와 List Control에 표 형태로 표시하고, 선택한 셀의 값을 수정하거나 글꼴을 변경할 수 있습니다.
수정된 데이터는 CSV 파일로 저장할 수 있습니다.

2차원 벡터를 이용하여 CSV 파일마다 서로 다른 열 개수를 처리할 수 있도록 구현했으며,
OwnerData와 Owner Draw를 활용하여 데이터 관리 및 화면 출력 방식을 구성했습니다.


## 1. 개발 환경

| 구분 | 내용 |
| --- | --- |
| Language | C++ |
| Framework | MFC (Microsoft Foundation Classes) |
| IDE | Visual Studio |
| OS | Windows |
| Graphics | Windows GDI |
| STL | std::vector |

## 2. 주요 기능

| 기능 | 설명 |
| --- | --- |
| Open | CSV 파일을 선택하여 데이터를 불러옵니다. |
| List Control | CSV 파일의 전체 행과 열을 Report 형식으로 표시합니다. |
| Edit | 선택한 셀의 데이터를 수정합니다. |
| Save | 열 제목과 수정된 데이터를 CSV 파일로 저장합니다. |
| Close | 현재 데이터와 List Control을 초기화합니다. |
| Font | List Control과 편집창의 글꼴 및 크기를 변경합니다. |
| OwnerData | List Control에서 요청한 셀의 데이터를 제공합니다. |
| Owner Draw | 각 셀의 배경색, 테두리 및 텍스트를 직접 그립니다. |
| 데이터 유효성 검사 | 데이터 행의 열 개수가 헤더와 일치하는지 검사합니다. |

### CSV 불러오기

<img width="1139" height="653" alt="image" src="https://github.com/user-attachments/assets/91855f07-288b-4dbd-9fd3-7394f91646c2" />

### 셀 편집

<img width="1138" height="653" alt="image" src="https://github.com/user-attachments/assets/e8ae90f9-a91c-4edc-9fb8-4c3615e4d005" />

### 글꼴 변경

<img width="1139" height="654" alt="image" src="https://github.com/user-attachments/assets/dd91eea0-e5bc-49bc-82cb-e3b1dd78ce17" />


## 3. 프로젝트 구조

MFC의 Dialog 기반 애플리케이션으로 구성했습니다.

| 클래스 | 역할 |
| --- | --- |
| `CDialogEx` | 메인 다이얼로그 구성 및 이벤트 처리 |
| `CListCtrl` | CSV 데이터 표시 및 셀 선택 |
| `CEdit` | 선택한 셀의 데이터 출력 및 수정 |
| `CFileDialog` | 파일 열기 및 저장 경로 선택 |
| `CStdioFile` | CSV 파일 입출력 |
| `CFontDialog` | 글꼴 및 크기 선택 |
| `CFont` | 글꼴 생성 및 관리 |
| `CString` | 문자열 저장 및 처리 |
| `CDC` | 셀 영역 및 텍스트 출력 |
| `CBrush`, `CPen` | 셀 배경색 및 테두리 출력 |

### 데이터 관리

- CSV 파일의 열 제목과 데이터 행을 분리하여 저장
- 2차원 벡터를 이용한 가변 열 데이터 관리
- 행과 열의 인덱스를 이용한 개별 셀 접근
- 데이터 행과 헤더의 열 개수 일치 여부 검사

### 사용자 입력 및 화면 출력

- 버튼 클릭 이벤트를 이용한 파일 및 데이터 관리
- 마우스 입력을 이용한 셀 선택
- OwnerData를 이용한 데이터 제공
- Owner Draw를 이용한 사용자 지정 화면 출력

## 4. 핵심 구현

### 4.1 CSV 파일 읽기 및 파싱

`CFileDialog`를 이용하여 CSV 파일을 선택하고
`CStdioFile::ReadString()`을 이용하여 파일의 내용을 순차적으로 읽습니다.

`mRowString()` 함수에서 쉼표를 기준으로 각 필드를 구분하고
분리된 문자열을 `std::vector<CString>`에 저장합니다.

CSV 파일을 읽는 과정에서 다음과 같은 경우를 고려했습니다.

- 쉼표를 기준으로 구분되는 일반적인 필드
- 큰따옴표 내부에 쉼표가 포함된 필드
- 여러 줄에 걸쳐 작성된 필드
- 헤더와 데이터 행의 열 개수가 일치하지 않는 경우

첫 번째 레코드는 열 제목으로 처리하고 이후 레코드는 데이터 행으로 저장합니다.

### 4.2 2차원 벡터를 이용한 데이터 관리

초기에는 `Person` 클래스에 9개의 멤버 변수를 선언하여
각 열의 데이터를 개별적으로 관리했습니다.

이러한 구조에서는 CSV 파일의 열 개수가 변경될 경우
클래스의 멤버 변수와 데이터 처리 코드를 함께 수정해야 하는 문제가 있었습니다.

이를 개선하기 위해 열 제목과 데이터 행을 다음과 같은 구조로 변경했습니다.

```cpp
std::vector<CString> m_vecHeader{};
std::vector<std::vector<CString>> m_vecData{};
```

| 멤버 변수 | 역할 |
| --- | --- |
| `m_vecHeader` | CSV 파일의 열 제목 저장 |
| `m_vecData` | CSV 파일의 전체 데이터 행 저장 |
| `m_nSelRow` | 선택한 셀의 행 인덱스 |
| `m_nSelCol` | 선택한 셀의 열 인덱스 |

각 데이터 행은 `push_back()`을 이용하여 추가합니다.

```cpp
m_vecData.push_back(arr);
```

저장된 데이터는 행과 열의 인덱스를 이용하여 접근합니다.

```cpp
m_vecData[m_nSelRow][m_nSelCol]
```

이를 통해 CSV 파일의 열 개수가 달라지더라도 동일한 데이터 관리 및
편집 코드를 사용할 수 있도록 개선했습니다.

### 4.3 OwnerData를 이용한 데이터 표시

`CListCtrl`에 `LVS_OWNERDATA` 스타일을 적용하여
가상 리스트 컨트롤(Virtual List Control)을 구성했습니다.

`SetItemCount()`를 이용하여 List Control에 표시할 데이터 행의 개수를 설정합니다.

```cpp
m_listCtrl.SetItemCount((int)m_vecData.size());
```

List Control에서 `LVN_GETDISPINFO` 알림이 발생하면
요청받은 행과 열의 인덱스를 이용하여 `m_vecData`에서 해당 데이터를 가져옵니다.

| 항목 | 역할 |
| --- | --- |
| `LVS_OWNERDATA` | 가상 리스트 컨트롤 스타일 |
| `SetItemCount()` | 표시할 데이터 행 개수 설정 |
| `LVN_GETDISPINFO` | 항목의 표시 정보 요청 |
| `iItem` | 요청받은 행 인덱스 |
| `iSubItem` | 요청받은 열 인덱스 |

실제 데이터는 2차원 벡터에서 관리하고 List Control의 요청에 따라
필요한 문자열을 전달하도록 구현했습니다.

### 4.4 선택한 셀의 데이터 편집

`SubItemHitTest()`를 이용하여 마우스로 클릭한 셀의
행과 열 인덱스를 가져옵니다.

선택한 셀의 데이터를 `CEdit`에 표시하고 Edit 버튼을 누르면
편집창에 입력된 문자열을 해당 셀에 반영합니다.

```cpp
m_vecData[m_nSelRow][m_nSelCol] = strNew;
m_listCtrl.Invalidate();
```

데이터 편집 과정은 다음과 같습니다.

1. 마우스 클릭을 통해 셀을 선택합니다.
2. 선택한 셀의 행과 열 인덱스를 저장합니다.
3. 해당 셀의 문자열을 편집창에 표시합니다.
4. 사용자가 문자열을 수정합니다.
5. Edit 버튼을 누르면 변경된 문자열을 벡터에 저장합니다.
6. `Invalidate()`를 호출하여 화면 갱신을 요청합니다.

### 4.5 CSV 파일 저장

`CFileDialog`를 이용하여 저장 경로를 선택하고
`CStdioFile`을 이용하여 데이터를 CSV 파일로 저장합니다.

열 제목과 데이터 행을 순차적으로 출력하며,
필드 내부에 쉼표 또는 큰따옴표가 포함된 경우 CSV 형식에 맞게 처리합니다.

- 열 제목을 첫 번째 레코드에 저장
- 각 데이터 행을 순서대로 저장
- 필드 사이에 쉼표 삽입
- 필요한 필드에 큰따옴표 및 이스케이프 처리 적용

### 4.6 글꼴 변경

`CFontDialog`를 이용하여 사용자가 원하는 글꼴과 크기를 선택할 수 있도록 구현했습니다.

| 함수 | 역할 |
| --- | --- |
| `CFontDialog::DoModal()` | 글꼴 선택 다이얼로그 실행 |
| `CFont::CreatePointFont()` | 선택한 글꼴을 기반으로 폰트 객체 생성 |
| `SetFont()` | 생성된 폰트 객체를 컨트롤에 적용 |

선택한 글꼴은 List Control과 편집창에 적용됩니다.

### 4.7 Owner Draw를 이용한 사용자 지정 그리기

`OnDrawItem()`을 이용하여 List Control의 각 셀을 직접 그리도록 구현했습니다.

`GetSubItemRect()`를 이용하여 각 셀의 영역을 가져오고
`CDC`와 GDI 객체를 이용하여 배경색, 테두리 및 텍스트를 출력합니다.

| 클래스 및 함수 | 역할 |
| --- | --- |
| `GetSubItemRect()` | 각 셀의 영역 좌표 가져오기 |
| `CBrush` | 셀 배경색 지정 |
| `CPen` | 셀 테두리 색상 및 굵기 지정 |
| `Rectangle()` | 셀 배경 및 테두리 출력 |
| `SetTextColor()` | 텍스트 색상 지정 |
| `TextOut()` | 셀 데이터 출력 |
| `SelectObject()` | GDI 객체 선택 및 기존 객체 복원 |

셀의 배경은 Rose Gold 색상으로 지정하고,
검은색 테두리와 흰색 텍스트를 적용했습니다.

그리기 작업이 완료된 후에는 `SelectObject()`를 이용하여
기존 GDI 객체를 복원하도록 구현했습니다.

### 4.8 개발 과정에서 발생한 문제 및 해결

#### CSV 필드 분리 오류

**문제점**

다음과 같이 큰따옴표 내부에 쉼표가 포함된 필드가
두 개의 열로 분리되는 문제가 발생했습니다.

```csv
"유,무상/신분증"
```

**원인**

큰따옴표 내부의 문자열인지 판단하는 `bQuote` 변수의
상태 반전 처리에 오류가 있었습니다.

**해결 방법**

큰따옴표를 만났을 때 `bQuote`의 상태를 변경하는 로직을 수정하여
인용된 필드 내부의 쉼표가 구분자로 처리되지 않도록 개선했습니다.

#### 파일 스트림 오류

**문제점**

데이터 행의 열 개수가 헤더와 일치하지 않는 경우
오류 메시지가 출력된 이후 파일 읽기 과정에서 추가 오류가 발생했습니다.

**원인**

오류 처리 과정에서 파일을 닫은 후 함수가 종료되지 않아
닫힌 파일에 대해 `ReadString()`이 다시 호출되었습니다.

**해결 방법**

열 개수 검사 조건문과 함수 종료 처리를 수정하여
오류 발생 시 파일을 닫고 데이터를 초기화한 후
`return`을 통해 파일 읽기 작업을 종료하도록 개선했습니다.

## 5. 빌드 및 실행 방법

1. Visual Studio를 설치합니다.
2. Visual Studio Installer에서 다음 구성 요소를 설치합니다.
   - C++를 사용한 데스크톱 개발
   - 프로젝트의 MSVC 도구 집합에 맞는 MFC 구성 요소
3. 프로젝트의 솔루션 파일(.sln)을 실행합니다.
4. `Ctrl + Shift + B`를 눌러 빌드합니다.
5. `F5`를 눌러 프로그램을 실행합니다.

### 5.1 예제 데이터

프로그램의 기능을 테스트하기 위해 다음과 같은 CSV 파일을 사용했습니다.

| 구분 | 내용 |
| --- | --- |
| 파일명 | MemberList.CSV |
| 열 개수 | 24개 |
| 행 개수 | 192개 |
| 주요 데이터 | 카드번호, 사용자 이름, 발급 횟수, 카드 종류, 출입 스케줄 등 |

### 5.2 프로그램 사용 방법

1. Open 버튼을 눌러 CSV 파일을 선택합니다.
2. List Control에 출력된 데이터를 확인합니다.
3. 수정할 셀을 선택합니다.
4. 편집창에서 해당 셀의 데이터를 수정합니다.
5. Edit 버튼을 눌러 변경된 데이터를 반영합니다.
6. Save 버튼을 눌러 CSV 파일로 저장합니다.

> 현재 지원하는 파일 형식은 CSV(.csv)이며,
> Excel 통합문서(.xlsx)는 지원하지 않습니다.

## 6. 향후 개선 사항

- [ ] 다양한 CSV 문자 인코딩 지원 및 검증
- [ ] 잘못된 CSV 형식에 대한 상세 오류 메시지 제공
- [ ] 데이터 검색 기능 추가
- [ ] 열 단위 데이터 정렬 기능 추가
- [ ] 입력값 유효성 검사 강화
- [ ] CSV 저장 및 재불러오기 테스트 확대
- [ ] 대용량 데이터 처리 성능 검증 및 최적화

## 7. 학습 내용

- MFC Dialog 기반 애플리케이션 구조 이해 및 활용
- 메시지 맵과 컨트롤 알림을 이용한 이벤트 기반 프로그래밍
- CListCtrl의 Report 형식 및 OwnerData 동작 방식 이해
- CStdioFile을 이용한 파일 입출력
- CSV 파일 파싱 및 문자열 처리
- STL 2차원 벡터를 활용한 가변 열 데이터 관리
- 마우스 입력을 이용한 개별 셀 선택 및 데이터 편집
- CDC와 Windows GDI를 활용한 Owner Draw 구현
- SelectObject()를 이용한 GDI 객체 관리
- 데이터 구조 변경을 통한 확장성 및 유지보수성 개선
- 디버깅을 통한 CSV 파싱 오류 및 파일 스트림 오류 해결
