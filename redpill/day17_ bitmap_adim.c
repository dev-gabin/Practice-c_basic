#include <stdio.h>
#include <stdint.h>

#define RESOURCE_COUNT 20
#define BITMAP_SIZE ((RESOURCE_COUNT + 7) / 8)   // 20개 자원 담으려면 3바이트 필요 (올림 계산)

// resource_id의 비트를 1로 켬 (할당)
void set_bit(uint8_t *bitmap, int resource_id)
{
    if (resource_id < 0 || resource_id >= RESOURCE_COUNT) return;   // 범위 밖 방어
    int byte_idx = resource_id / 8;   // 몇 번째 바이트인지
    int bit_pos = resource_id % 8;     // 그 바이트 안에서 몇 번째 비트인지
    bitmap[byte_idx] |= (1 << bit_pos);   // 그 자리만 1로 켬 (OR 연산)
}

// resource_id의 비트를 0으로 끔 (해제)
void clear_bit(uint8_t *bitmap, int resource_id)
{
    if (resource_id < 0 || resource_id >= RESOURCE_COUNT) return;   // 범위 밖 방어
    int byte_idx = resource_id / 8;
    int bit_pos = resource_id % 8;
    bitmap[byte_idx] &= ~(1 << bit_pos);   // 그 자리만 0으로 끔 (AND + 반전)
}

// resource_id이 지금 사용 중인지(1) 아닌지(0) 확인
int get_bit(uint8_t *bitmap, int resource_id)
{
    if (resource_id < 0 || resource_id >= RESOURCE_COUNT) return -1;   // 범위 밖이면 -1(무효값) 반환
    int byte_idx = resource_id / 8;
    int bit_pos = resource_id % 8;
    return (bitmap[byte_idx] >> bit_pos) & 1;   // 그 자리 비트만 뽑아서 읽음
}




int main(void)
{
    uint8_t bitmap[BITMAP_SIZE] = {0};   // 처음엔 전부 0 (전부 비어있음)

    printf("=== Day 17: Bitmap Manager ===\n\n");

    // 0~7번 자원을 순서대로 할당
    for (int i = 0; i < 8; i++)
    {
        set_bit(bitmap, i);   
        int byte_idx = i / 8;
        int bit_pos = i % 8;
        printf(">> Index %d allocated. (Byte %d, Bit %d set)\n", i, byte_idx, bit_pos);
    }


    printf("[Bitmap Visual] ");
    for (int i = 0; i < BITMAP_SIZE; i++)
    {
        // 마지막 바이트는 남은 자원 개수만큼만 출력 (패딩 비트는 안 찍음)
        int bits_in_byte = (i == BITMAP_SIZE - 1 && RESOURCE_COUNT % 8 != 0) ? RESOURCE_COUNT % 8 : 8;
        for (int b = 0; b < bits_in_byte; b++)   // bit0(낮은 자리)부터 출력
            printf("%d", (bitmap[i] >> b) & 1);
        printf(" | ");
    }
    printf("\n\n");

    // 2번 자원 해제 테스트
    printf("Freeing index 2...\n");
    clear_bit(bitmap, 2);
    printf(">> Index 2 freed. (Byte %d, Bit %d cleared)\n", 2 / 8, 2 % 8);

    printf("[Bitmap Visual] ");
    for (int i = 0; i < BITMAP_SIZE; i++)
    {
        int bits_in_byte = (i == BITMAP_SIZE - 1 && RESOURCE_COUNT % 8 != 0) ? RESOURCE_COUNT % 8 : 8;
        for (int b = 0; b < bits_in_byte; b++)
            printf("%d", (bitmap[i] >> b) & 1);
        printf(" | ");
    }
    printf("\n\n");

    // 다시 2번 자원 할당 (해제됐던 자리가 재사용되는지 확인)
    printf("Allocating again (expecting index 2)...\n");
    set_bit(bitmap, 2);
    printf(">> Index 2 allocated. (Byte %d, Bit %d set)\n", 2 / 8, 2 % 8);

    printf("[Bitmap Visual] ");
    for (int i = 0; i < BITMAP_SIZE; i++)
    {
        int bits_in_byte = (i == BITMAP_SIZE - 1 && RESOURCE_COUNT % 8 != 0) ? RESOURCE_COUNT % 8 : 8;
        for (int b = 0; b < bits_in_byte; b++)
            printf("%d", (bitmap[i] >> b) & 1);
        printf(" | ");
    }
    printf("\n");

    return 0;
}
