# Number Baseball Multiplayer (Unreal Engine C++)

멀티플레이 환경에서 숫자 야구 게임을 구현한 프로젝트입니다.  
플레이어들은 랜덤으로 생성된 비밀 숫자를 추측하며, 스트라이크/볼/아웃 판정을 통해 승부를 겨룹니다.  

### 1. 기본 설정 (클라이언트 모드, 2명 플레이어)
1. Unreal Editor 상단의 **Play 버튼 옆 ▼** 클릭
2. **Number of Players** → `2` (플레이어 2명 시뮬레이션)
3. **Net Mode** → `Play As Client`
   - 이 경우, **2개의 클라이언트**가 실행되며, 에디터가 호스트 서버 역할을 담당합니다.
   - 각 클라이언트는 별도의 **PlayerController**를 가집니다.
     
### 2. 디버깅 설정 (로그 확인 필요 시)
멀티플레이 환경에서 서버와 클라이언트를 따로 띄우고 로그를 보려면 아래 설정이 필요합니다.

1. 다시 **Play 버튼 옆 ▼** 클릭
2. **Advanced Settings** 선택
3. 아래 항목을 변경:
   - **Run Under One Process** → `true`  
     (모든 프로세스를 하나의 콘솔에서 실행하여, 로그를 한 곳에서 확인 가능)
   - **Separate Server** → `false`  
     (서버를 별도 프로세스로 실행하고, 클라이언트 2개를 접속시킴)

---

## 프로젝트 소개
이 프로젝트는 **Unreal Engine 5 + C++** 기반으로 제작되었으며, GameMode와 GameState를 활용해 서버-클라이언트 구조에서 동기화되는 게임 로직을 구현했습니다.  

주요 특징:
- **턴 제어 시스템**: 각 플레이어가 순서대로 입력
- **난수 생성**: 매 게임마다 1~9 중 3자리 고유 숫자 생성
- **판정 로직**: 스트라이크/볼/아웃 결과 반환
- **상태 관리**: 플레이어별 시도 횟수, 승리/무승부 체크
- **UI 동기화**: 남은 시간과 현재 턴 플레이어 표시  

---

## 필수 기능
<sub>플레이어 입력 시 왼쪽 상단에 알림 및 게임 판정</sub>

<img width="3421" height="1262" alt="Screenshot 2025-09-04 165530" src="https://github.com/user-attachments/assets/d91cbf9b-1239-48fc-952a-ad0cd1b89a09" />
<sub>두 플레이어가 모두 최대 기회를 다 소진했을 때 Draw 알림 (한 명이라도 승리하면 승리 알림)</sub>

<img width="626" height="473" alt="Screenshot 2025-09-04 165602" src="https://github.com/user-attachments/assets/943583a0-a267-46c8-a0e9-8448d8e85266" />

### GameMode 서버 로직
- `ANTGameModeBase`에서 **게임의 전체 진행**을 관리
- 서버에서 난수 생성, 입력 검증, 승리/무승부 판정 수행

### 난수 생성 로직
- `GenerateSecretNumber()`에서 중복 없는 3자리 숫자 생성
- `TArray<int32>`와 `FMath::RandRange` 활용

### 판정 로직
- `JudgeResult()`에서 **Strike / Ball / Out** 판정
- 예시: `123` → `132` 입력 시 `1S2B`

### 시도 횟수 및 상태 관리
- `ANTPlayerState`에서 `CurrentGuessCount`, `MaxGuessCount` 관리
- 시도 초과 시 자동으로 무승부 판정에 반영

### 승리, 무승부, 게임 리셋
- 3스트라이크 → 승리
- 모든 플레이어가 시도 소진 → 무승부
- `ResetGame()` 호출 시 비밀 숫자 갱신 및 상태 초기화

### C++ 라이브러리 작성
- `NBCTalkFunctionLibrary`에 메시지 출력 및 공용 유틸리티 구현  

---

## 도전 기능
<sub>왼쪽 중앙에 어떤 플레이어의 차례인지 현재 턴이 몇 초 남았는지 업데이트 및 본인 턴이 아니었는데 입력 시 해당 플레이어에게 알림 </sub>

<img width="3228" height="1251" alt="Screenshot 2025-09-04 165537" src="https://github.com/user-attachments/assets/e7e2fe7e-601c-4a9b-b6b1-743fc89c77dd" />

### 턴 제어 기능
- `StartTurnTimer()`, `OnTurnTimerExpired()`로 턴 관리
- 플레이어별 입력 제한, 시간 초과 시 자동 패널티
- `GameState`를 통해 UI에 현재 턴과 남은 시간을 동기화

### 게임 고도화
- 클라이언트 측에서 **UI 위젯 (`WBP_TurnTimer`)** 생성
- `OnRep_RemainingTime`, `OnRep_CurrentTurnPlayerName`으로 UI 자동 갱신
- 부정 입력 시 경고 메시지 출력 (`Not your turn!`)

---

## 구현 과정

1. **GameMode (서버 중심 로직)**
   - 비밀 숫자 생성 및 관리
   - 플레이어 입력 검증 → 결과 판정
   - 턴 순서 및 타이머 제어

2. **GameState (동기화 데이터)**
   - 현재 턴 플레이어 이름
   - 남은 시간
   - `ReplicatedUsing`을 통해 클라이언트에 반영

3. **PlayerController (UI와 상호작용)**
   - 채팅 입력, 알림 출력
   - TurnTimer UI를 생성해 뷰포트에 추가

4. **UI (UMG + C++)**
   - `WBP_TurnTimer`에서 플레이어 이름과 남은 시간을 출력
   - `SetTurnInfo()`로 텍스트 갱신  

---

## 사용된 언리얼 엔진 요소
- `AGameModeBase`, `AGameStateBase`, `APlayerController`, `APlayerState`
- `TArray`, `TSet` 등 UE 컨테이너
- `FTimerHandle` + `GetWorld()->GetTimerManager()`
- **UI 시스템**: UMG, `UTextBlock`, C++에서 `BindWidget` 활용
