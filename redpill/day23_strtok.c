#include <stdio.h>
#include <string.h>

char* my_strtok(const char* str, char delim)
{
    static const char* current = NULL;   // 함수가 끝나도 값이 유지됨 (상태 저장)
    static char token[64];                 // 잘라낸 토큰을 담을 공간 (원본 안 건드리려고 복사)

    if (str != NULL)   // 새 문자열이 들어오면, 처음부터 다시 시작
        current = str;

    if (current == NULL || *current == '\0')
        return NULL;   // 더 이상 자를 게 없음

    int i = 0;
    while (*current != '\0' && *current != delim && i < (int)sizeof(token) - 1)
    {
        token[i++] = *current;
        current++;
    }
    token[i] = '\0';

    while (*current != '\0' && *current != delim)   // 버퍼보다 긴 토큰은 남은 부분을 건너뜀
        current++;

    if (*current == delim)
        current++;   // 구분자 다음 위치로 이동

    return token;
}

int main(void)
{
    printf("=== Day 23: Safe String Tokenizer (static) ===\n\n");

    const char* input = "GPS,37.5665,126.9780,20260213";
    char delim = ',';

    printf("Input Data: \"%s\"\n", input);
    printf("Delimiter : '%c'\n\n", delim);

    char* token;
    int count = 1;

    token = my_strtok(input, delim);
    while (token != NULL)
    {
        printf("Token %d: %s\n", count++, token);
        token = my_strtok(NULL, delim);   // NULL 넘기면 "이어서 계속" 자름
    }

    printf("\n>> Original string check: \"%s\"\n", input);
    printf(">> (Original string remains unmodified)\n");

    return 0;
}