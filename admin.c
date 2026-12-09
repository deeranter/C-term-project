#include "elevator.h"

#define PW_MAX        32
#define MAX_MAINT      4          // 동시 점검 가능 최대 대수

static char admin_pw[PW_MAX] = "admin123!";   // 기본 비밀번호 (정책 만족)
#define PW_FILE "admin_pw.txt"      // 비밀번호 저장 파일

// 비밀번호를 파일에 저장: 성공 0, 실패 -1
static int save_password(void) {
    FILE *f = NULL;
    if (fopen_s(&f, PW_FILE, "w") != 0 || f == NULL) {
        return -1;                                  // 파일 열기 실패
    }
    if (fprintf(f, "%s\n", admin_pw) < 0) {         // 쓰기 오류 검사
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

// 프로그램 시작 후 최초 1회만 파일에서 비밀번호 로드
static void load_password(void) {
    static int loaded = 0;
    FILE *f = NULL;
    char buf[PW_MAX];

    if (loaded) return;
    loaded = 1;

    if (fopen_s(&f, PW_FILE, "r") != 0 || f == NULL) {
        // 파일이 없으면 기본 비밀번호로 새로 생성
        if (save_password() != 0)
            printf("[경고] 비밀번호 파일을 생성하지 못했습니다. 기본 비밀번호를 사용합니다.\n");
        return;
    }

    if (fgets(buf, sizeof(buf), f) != NULL) {
        buf[strcspn(buf, "\r\n")] = '\0';           // 개행 제거
        if (check_pw_policy(buf) == 0) {            // 정책에 맞는 경우에만 적용
            strcpy_s(admin_pw, PW_MAX, buf);
        } else {
            printf("[경고] 저장된 비밀번호가 정책에 맞지 않아 기본값을 사용합니다.\n");
        }
    }
    fclose(f);
}

// 비밀번호 정책 검사: 8자 이상 + 숫자 1개 이상 + 특수문자 1개 이상
static int check_pw_policy(const char *pw) {
    int len = (int)strlen(pw), has_digit = 0, has_special = 0;
    if (len < 8 || len >= PW_MAX) return -1;
    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)pw[i];
        if (isdigit(c)) has_digit = 1;
        else if (ispunct(c)) has_special = 1;
    }
    return (has_digit && has_special) ? 0 : -1;
}

// 비밀번호 입력 (화면에는 * 로 표시)
static void read_password(const char *prompt, char *buf, int size) {
    int n = 0, c;
    printf("%s", prompt);
    while ((c = _getch()) != '\r' && c != '\n') {
        if (c == 8) {                                   // 백스페이스
            if (n > 0) { n--; printf("\b \b"); }
        } else if (c == 0 || c == 224) {                // 방향키 등 특수키 무시
            _getch();
        } else if (c >= 32 && c < 127 && n < size - 1) {
            buf[n++] = (char)c;
            putchar('*');
        }
    }
    buf[n] = '\0';
    printf("\n");
}

// 관리자 인증 (3회 실패 시 거부)
static int admin_login(void) {
    char input[PW_MAX];
    load_password();  
    for (int attempt = 1; attempt <= 3; attempt++) {
        read_password("관리자 비밀번호: ", input, PW_MAX);
        if (strcmp(input, admin_pw) == 0) return 0;
        printf("[오류] 비밀번호가 틀렸습니다. (%d/3)\n", attempt);
    }
    printf("[거부] 인증에 실패했습니다.\n");
    Sleep(1000);
    return -1;
}

static int count_maint(void) {
    int cnt = 0;
    for (int i = 0; i < MAX_ELEVATORS; i++)
        if (elevators[i].is_moving == STATE_MAINT) cnt++;
    return cnt;
}

// 1. 실시간 모니터링 (시뮬레이션을 계속 진행하며 표시, 아무 키나 누르면 종료)
static void admin_monitor(void) {
    while (!_kbhit()) {
        agent_call();
        ev_moving();
        clear_screen();
        view();
        printf("  점검 중: %d / %d대\n", count_maint(), MAX_MAINT);
        printf("  [관리자 모니터링] 아무 키나 누르면 메뉴로 돌아갑니다.\n");
        Sleep(500);
    }
    _getch();
    clear_screen();
}

// 2. 점검 설정/해제 (토글)
static void admin_maintenance(void) {
    int no;
    clear_screen();
    view();
    printf("  점검 중: %d / %d대\n\n", count_maint(), MAX_MAINT);

    if (read_int("점검 설정/해제할 호기 번호 (1~5, 0: 취소): ", &no) != 0 ||
        no < 0 || no > MAX_ELEVATORS) {
        printf("[예외] 올바른 번호를 입력해 주세요.\n");
        Sleep(1000);
        return;
    }
    if (no == 0) return;

    Elevator *ev = &elevators[no - 1];

    if (ev->is_moving == STATE_MAINT) {                 // 해제
        ev->is_moving = STATE_IDLE;
        ev->direction = DIR_STOP;
        printf("[완료] %d호기 점검이 해제되었습니다.\n", no);
    } else {                                            // 설정
        if (count_maint() >= MAX_MAINT) {
            printf("[거부] 동시 점검은 최대 %d대까지 가능합니다.\n", MAX_MAINT);
        } else if (ev->is_moving != STATE_IDLE || ev->weight > 0 || ev->target_count > 0) {
            printf("[거부] %d호기는 운행 중이거나 승객이 있어 점검할 수 없습니다.\n", no);
        } else {
            ev->is_moving = STATE_MAINT;
            ev->direction = DIR_STOP;
            printf("[완료] %d호기가 점검 중으로 설정되었습니다.\n", no);
        }
    }
    Sleep(1200);
}

// 3. 비밀번호 변경
static void admin_change_pw(void) {
    char cur[PW_MAX], np[PW_MAX], np2[PW_MAX];

    read_password("현재 비밀번호: ", cur, PW_MAX);
    if (strcmp(cur, admin_pw) != 0) {
        printf("[오류] 현재 비밀번호가 일치하지 않습니다.\n");
        Sleep(1000);
        return;
    }
    read_password("새 비밀번호 (8자 이상, 숫자+특수문자 포함): ", np, PW_MAX);
    if (check_pw_policy(np) != 0) {
        printf("[오류] 비밀번호 정책(8자 이상, 숫자·특수문자 각 1개 이상)을 만족하지 않습니다.\n");
        Sleep(1500);
        return;
    }
    read_password("새 비밀번호 확인: ", np2, PW_MAX);
    if (strcmp(np, np2) != 0) {
        printf("[오류] 새 비밀번호가 서로 다릅니다.\n");
        Sleep(1000);
        return;
    }
    strcpy_s(admin_pw, PW_MAX, np);
    if (save_password() == 0) {
        printf("[완료] 비밀번호가 변경되어 파일(%s)에 저장되었습니다.\n", PW_FILE);
    } else {
        printf("[경고] 비밀번호는 변경되었으나 파일 저장에 실패했습니다.\n");
        printf("       (프로그램 종료 시 이전 비밀번호로 돌아갑니다)\n");
    }
    Sleep(1000);
}

void admin_menu(void) {
    int sel;

    clear_screen();
    printf("================ [ 관리자 모드 ] ================\n");
    if (admin_login() != 0) return;

    while (1) {
        clear_screen();
        printf("================ [ 관리자 메뉴 ] ================\n");
        printf("  [1] 엘리베이터 실시간 모니터링\n");
        printf("  [2] 점검 설정 / 해제\n");
        printf("  [3] 비밀번호 변경\n");
        printf("  [0] 관리자 모드 종료\n");
        printf("==================================================\n");

        if (read_int("선택: ", &sel) != 0) {
            printf("[예외] 숫자를 입력해 주세요.\n");
            Sleep(800);
            continue;
        }
        switch (sel) {
            case 1: admin_monitor();     break;
            case 2: admin_maintenance(); break;
            case 3: admin_change_pw();   break;
            case 0: return;
            default:
                printf("[예외] 0~3 중에서 선택해 주세요.\n");
                Sleep(800);
        }
    }
}