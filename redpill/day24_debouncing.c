#include <stdio.h>
#include <assert.h>

#define DEBOUNCE_N 3   // 연속 N번 같아야 안정된 상태로 인정

// 새 raw 값을 반영하고, 상태가 바뀌었으면 1을 반환
// counter는 "raw가 직전 raw와 몇 번 연속 동일했는지"를 센다 (제약조건: 연속 N번 동일해야 상태 변경)
int Debounce(int raw, int* stable_output, int* last_sample, int* counter)
{
    if (stable_output == NULL || last_sample == NULL || counter == NULL)   // 잘못된 호출은 상태 변화 없음으로 무시
        return 0;

    if (raw == *last_sample)
        (*counter)++;               // 직전 샘플과 같으면 연속 횟수 누적
    else
    {
        *last_sample = raw;         // 값이 바뀌면 새 값 기준으로 연속 횟수 새로 시작
        *counter = 1;
    }

    if (raw == *stable_output)
    {
        *counter = 0;                // 이미 안정된 값과 같으면 대기 중인 변경이 없음
        return 0;
    }

    if (*counter >= DEBOUNCE_N)
    {
        *stable_output = raw;        // N번 연속으로 동일해야만 진짜 상태 변화로 인정
        *counter = 0;
        return 1;
    }

    return 0;
}

int main(void)
{
    printf("=== Day 24: Button Debouncing Logic ===\n\n");
    printf("Condition: %d consecutive samples required.\n\n", DEBOUNCE_N);

    int raw_input[] = { 0, 0, 1, 0, 1, 1, 1, 1, 1, 0 };
    const char* note[] = {
        NULL, NULL,
        "노이즈 발생 (카운트 시작)",
        "다시 0 복귀 (카운트 리셋!)",
        "진신호 시작",
        NULL,
        "3회 연속 성공으로 상태 변경",
        NULL, NULL,
        "노이즈 무시"
    };
    int n = sizeof(raw_input) / sizeof(raw_input[0]);
    assert(n == (int)(sizeof(note) / sizeof(note[0])));   // raw_input과 note가 길이 안 맞으면 즉시 발견

    int stable_output = 0;
    int last_sample = 0;
    int counter = 0;

    printf("Step | Raw Input | Counter | Output (Stable)\n");
    printf("-----+-----------+---------+-----------------\n");

    for (int i = 0; i < n; i++)
    {
        int changed = Debounce(raw_input[i], &stable_output, &last_sample, &counter);

        if (changed)
            printf(">> [State Changed] to %d\n", stable_output);

        printf("%4d | %9d | %7d | %15d", i + 1, raw_input[i], counter, stable_output);

        if (note[i] != NULL)
            printf("   <-- %s\n", note[i]);
        else
            printf("\n");
    }

    return 0;
}
