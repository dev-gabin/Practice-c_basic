#include <stdio.h>

#define WINDOW_SIZE 5   // 최근 N개 데이터만 유지하는 윈도우 크기

// 슬라이딩 윈도우 이동 평균 필터 상태
typedef struct
{
    double buffer[WINDOW_SIZE];   // 최근 데이터 저장
    int head;                     // 다음에 덮어쓸 위치 (원형)
    int count;                    // 지금까지 채워진 개수 (최대 WINDOW_SIZE)
    double sum;                   // 현재 윈도우의 합 (매번 다시 더하지 않고 누적 관리)
} MovingAvgFilter;

void filter_init(MovingAvgFilter *f)
{
    f->head = 0;
    f->count = 0;
    f->sum = 0.0;
}

// raw를 필터에 반영 시도. 채택되면 1, 평균의 50%를 넘게 벗어나 버려지면 0을 반환.
// out_avg에는 반영 여부와 상관없이 이번 스텝의 최종 필터링 값(이전 평균 유지 포함)을 담음.
int filter_apply(MovingAvgFilter *f, double raw, double *out_avg)
{
    if (f->count > 0)
    {
        double current_avg = f->sum / f->count;
        double diff = raw - current_avg;
        if (diff < 0)
            diff = -diff;

        if (diff > current_avg * 0.5)   // 평균의 50%를 넘게 벗어나면 이상치로 버림
        {
            *out_avg = current_avg;
            return 0;
        }
    }

    if (f->count < WINDOW_SIZE)   // 윈도우가 아직 안 찼으면 그냥 채움
    {
        f->buffer[f->head] = raw;
        f->sum += raw;
        f->count++;
    }
    else   // 윈도우가 꽉 찼으면 가장 오래된 값만 빼고 새 값을 더함 (합계 재계산 X)
    {
        f->sum -= f->buffer[f->head];
        f->buffer[f->head] = raw;
        f->sum += raw;
    }
    f->head = (f->head + 1) % WINDOW_SIZE;

    *out_avg = f->sum / f->count;
    return 1;
}

int main(void)
{
    double raw_stream[] = {20.0, 22.0, 18.0, 25.0, 15.0, 20.0, 21.0, 19.0, 20.5, 20.0};
    int stream_len = sizeof(raw_stream) / sizeof(raw_stream[0]);

    MovingAvgFilter filter;
    filter_init(&filter);

    printf("=== Day 25: Moving Average Filter (Sliding Window) ===\n");
    printf("Window Size: %d\n\n", WINDOW_SIZE);

    printf("Step | Raw Input | Filtered Output\n");
    printf("-----+-----------+-----------------\n");

    for (int i = 0; i < stream_len; i++)
    {
        double avg;
        int accepted = filter_apply(&filter, raw_stream[i], &avg);

        printf("%4d | %9.1f | %15.1f", i + 1, raw_stream[i], avg);
        if (!accepted)
            printf("   (outlier, discarded)");
        printf("\n");
    }

    return 0;
}
