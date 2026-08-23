#include <stdio.h>
#include <stdlib.h>

typedef struct Timer {
    int id;
    int dt;       // Delta Time (바로 앞 타이머와의 차이)
    int total;    // 원래 설정한 시간 (출력용)
    struct Timer* next;
} Timer;

Timer* timer_list = NULL;

typedef enum { INSERT_HEAD, INSERT_MID } InsertPos;

typedef struct {
    int expired;      // 이번 tick에 만료된 타이머가 있으면 1
    int expired_id;
    int has_head;     // tick 이후 리스트가 비어있지 않으면 1
    int head_dt;
} TickResult;

InsertPos SetTimer(int id, int ms)
{
    Timer* new_timer = (Timer*)malloc(sizeof(Timer));
    new_timer->id = id;
    new_timer->total = ms;

    InsertPos pos;

    if (timer_list == NULL || ms < timer_list->dt)
    {
        // 맨 앞에 삽입
        pos = INSERT_HEAD;

        if (timer_list != NULL)
            timer_list->dt -= ms;

        new_timer->dt = ms;
        new_timer->next = timer_list;
        timer_list = new_timer;
    }
    else
    {
        // 중간/끝에 삽입할 위치 찾기
        pos = INSERT_MID;

        Timer* cur = timer_list;
        int sum = cur->dt;

        while (cur->next != NULL && ms >= sum + cur->next->dt)
        {
            sum += cur->next->dt;
            cur = cur->next;
        }

        new_timer->dt = ms - sum;

        if (cur->next != NULL)
            cur->next->dt -= new_timer->dt;

        new_timer->next = cur->next;
        cur->next = new_timer;
    }

    return pos;
}

TickResult Tick(void)
{
    TickResult result = { 0 };

    if (timer_list == NULL) return result;

    timer_list->dt--;

    if (timer_list->dt <= 0)
    {
        result.expired = 1;
        result.expired_id = timer_list->id;

        Timer* expired = timer_list;
        timer_list = timer_list->next;
        free(expired);
    }

    result.has_head = (timer_list != NULL);
    if (result.has_head)
        result.head_dt = timer_list->dt;

    return result;
}

int main(void)
{
    printf("=== Day 22: Software Timer (Delta List) ===\n\n");

    SetTimer(1, 10);
    SetTimer(2, 5);
    SetTimer(3, 15);

    printf("[Timer List] ");
    for (Timer* cur = timer_list; cur != NULL; cur = cur->next)
        printf("(ID:%d, dt:%d, total:%d) -> ", cur->id, cur->dt, cur->total);
    printf("NULL\n\n");

    printf(">> Start Ticking...\n");
    for (int t = 1; t <= 15; t++)
    {
        TickResult result = Tick();

        printf("Tick %2d: ", t);
        if (result.expired)
            printf("Timer %d expired!\n", result.expired_id);
        else if (result.has_head)
            printf("next in %d\n", result.head_dt);
        else
            printf("(no active timer)\n");

        if (result.expired)
        {
            printf("[Timer List] ");
            for (Timer* cur = timer_list; cur != NULL; cur = cur->next)
                printf("(ID:%d, dt:%d, total:%d) -> ", cur->id, cur->dt, cur->total);
            printf("NULL\n\n");
        }
    }

    printf("\nAll timers cleared.\n");

    return 0;
}