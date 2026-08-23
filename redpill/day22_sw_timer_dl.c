#include <stdio.h>
#include <stdlib.h>

typedef struct Timer {
    int id;
    int dt;                     // Delta Time (바로 앞 타이머와의 차이)
    int total;                  // 원래 설정한 시간 (출력용)
    void (*callback)(int id);   // 만료 시 실행할 콜백 함수
    struct Timer* next;
} Timer;

Timer* timer_list = NULL;

typedef enum { INSERT_HEAD, INSERT_MID } InsertPos;

InsertPos SetTimer(int id, int ms, void (*callback)(int id))
{
    Timer* new_timer = (Timer*)malloc(sizeof(Timer));
    new_timer->id = id;
    new_timer->total = ms;
    new_timer->callback = callback;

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

// 만료된 head가 있으면 콜백을 실행하고 제거.
// 리턴값: 남은 head의 dt (없으면 -1)
int Tick(void)
{
    if (timer_list == NULL) return -1;

    timer_list->dt--;

    if (timer_list->dt <= 0)
    {
        Timer* expired = timer_list;
        timer_list = timer_list->next;

        if (expired->callback != NULL)
            expired->callback(expired->id);

        free(expired);
    }

    return (timer_list != NULL) ? timer_list->dt : -1;
}

void OnTimerExpired(int id)
{
    printf(">> [Event] Timer %d expired! Action executed.\n", id);
}

int main(void)
{
    printf("=== Day 22: Software Timer (Delta List) ===\n\n");

    int ids[3] = { 1, 2, 3 };
    int mss[3] = { 10, 5, 15 };

    for (int i = 0; i < 3; i++)
    {
        InsertPos pos = SetTimer(ids[i], mss[i], OnTimerExpired);
        printf("Timer %d set (%d ms) [Inserted %s]\n",
               ids[i], mss[i], pos == INSERT_HEAD ? "at HEAD" : "in List");

        printf("[Timer List] ");
        for (Timer* cur = timer_list; cur != NULL; cur = cur->next)
            printf("(ID:%d, dt:%d, total:%d) -> ", cur->id, cur->dt, cur->total);
        printf("NULL\n");
    }

    printf("\n>> Start Ticking...\n");
    for (int t = 1; t <= 15; t++)
    {
        printf("Tick %d: ", t);

        int rem = Tick();
        if (rem >= 0)
            printf("Rem Head dt: %d\n", rem);
    }

    printf("All timers cleared.\n");

    return 0;
}
