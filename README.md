# Qtrainer_YB

ATmega2560 기반의 4버튼 입력 모니터링 시스템입니다. 4개의 스위치(좌손/우손/좌발/우발) 상태를 16x2 LCD에 표시하고, 버튼 누름 이벤트를 UART로 전송합니다.

## 하드웨어 사양

| 항목 | 내용 |
|---|---|
| MCU | ATmega2560 |
| 클럭 | 11.0592 MHz |
| LCD | YHC1602AR-B-B6WTDW (16x2, HD44780 호환) |
| UART | 115,200 baud, 8N1 |
| IDE | Atmel Studio 7 |
| 컴파일러 | AVR-GCC 5.4.0 |

## 핀 맵

| 기능 | 포트 | 핀 | 비고 |
|---|---|---|---|
| 버튼 입력 (LH/RH/LF/RF) | Port J | PJ0 ~ PJ3 | 내부 풀업, Active-Low |
| LCD RS | Port K | PK0 | |
| LCD RW | Port K | PK1 | |
| LCD E | Port K | PK2 | |
| LCD BL (백라이트) | Port K | PK3 | |
| LCD D4 ~ D7 | Port K | PK4 ~ PK7 | 4비트 모드 |
| UART0 TX/RX | 하드웨어 UART | — | 115,200 baud |

## 동작 설명

시작 시 LCD 첫 번째 줄에 `"Ready"` 메시지를 출력하고, UART로 `"System Ready"` 및 모니터링 대상 스위치 목록을 전송합니다.

이후 10ms 간격으로 Port J를 폴링하여 버튼 상태 변화를 감지합니다.

- **버튼 누름 감지 시:** LCD 두 번째 줄 해당 위치에 `X` 표시, UART로 버튼 번호(`1`~`4`) 전송
- **버튼 뗌 감지 시:** LCD 두 번째 줄 해당 위치에 `-` 표시

### LCD 표시 형식

```
Line 0: Ready
Line 1: [B1] [B2] [B3] [B4]
```

- `X` = 버튼 눌림 (Active)
- `-` = 버튼 안 눌림 (Inactive)

### 버튼 번호 매핑

| 번호 | 포트 핀 | 이름 |
|---|---|---|
| 1 | PJ0 | LH (Left Hand) |
| 2 | PJ1 | RH (Right Hand) |
| 3 | PJ2 | LF (Left Foot) |
| 4 | PJ3 | RF (Right Foot) |

## 소스 파일 구성

| 파일 | 설명 |
|---|---|
| `main.c` | 메인 로직. 버튼 폴링, LCD 업데이트, UART 이벤트 전송 |
| `uart.c` / `uart.h` | UART0 폴링 드라이버 (init, putc, puts, getc, available) |
| `lcd.c` / `lcd.h` | Peter Fleury의 HD44780 LCD 라이브러리 |
| `lcd_definitions.h` | LCD 핀 매핑 설정 (Port K 기반) |
| `atmel_start.c` | `system_init()` 래퍼 |
| `src/driver_init.c` | Atmel START 자동 생성 HAL 초기화 |
| `include/system.h` | `mcu_init()`: 미사용 주변장치 비활성화, 포트 초기 설정 |
| `Config/clock_config.h` | `F_CPU` 정의 (11059200UL) |

## 빌드 방법

Atmel Studio 7에서 `.cproj` 파일을 열어 빌드합니다.

CLI에서 빌드하려면 (AVR-GCC가 PATH에 있어야 함):

```bash
# Debug 빌드
make -C Debug -f Makefile all

# Release 빌드
make -C Release -f Makefile all
```

출력 파일 (`.elf`, `.hex`, `.eep`, `.lss`)은 `Debug/` 또는 `Release/` 디렉터리에 생성됩니다.

### 주요 컴파일러 플래그

```
-mmcu=atmega2560
-funsigned-char -funsigned-bitfields -fpack-struct -fshort-enums
-O1 (Debug) / -Og (Release)
```

## 설정 변경

| 설정 항목 | 변경 위치 |
|---|---|
| CPU 클럭 | `Config/clock_config.h` → `F_CPU` |
| LCD 핀 배치 | `lcd_definitions.h` |
| UART 보드레이트 | `main.c` → `uart_init()` 인자 |
