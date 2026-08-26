#include <stdio.h>
#include <stdint.h>

// 단일 연결 리스트의 노드 구조체
typedef struct Node
{
    uint8_t data;       // 현재 노드의 데이터
    struct Node *next;  // 다음 노드의 주소
} Node;


// 연결 리스트의 방향을 반대로 바꾸는 함수
void reverseList(Node **head)
{
    Node *prev = NULL;  // 이전 노드
    Node *curr = *head; // 현재 노드
    Node *next = NULL;  // 다음 노드 주소 임시 저장

    while (curr != NULL)
    {
        // 다음 노드의 주소를 먼저 저장
        next = curr->next;

        // 현재 노드가 이전 노드를 가리키도록 변경
        curr->next = prev;

        // prev와 curr을 한 칸씩 이동
        prev = curr;
        curr = next;
    }

    // 새로운 head 설정
    *head = prev;
}


int main(void)
{
    // 노드 생성
    Node node1 = {1, NULL};
    Node node2 = {2, NULL};
    Node node3 = {3, NULL};

    // 노드 연결
    // 1 -> 2 -> 3 -> NULL
    node1.next = &node2;
    node2.next = &node3;

    // 연결 리스트의 시작 노드
    Node *head = &node1;

    // 리스트 순회용 포인터
    Node *curr = head;


    // 역순 전 출력
    printf("Input  : ");

    while (curr != NULL)
    {
        printf("%d -> ", curr->data);
        curr = curr->next;
    }

    printf("NULL\n");


    // 연결 리스트 역순
    // 1 -> 2 -> 3 -> NULL
    // 3 -> 2 -> 1 -> NULL
    reverseList(&head);


    // curr은 위 반복문에서 NULL까지 이동했으므로
    // 변경된 head부터 다시 시작
    curr = head;


    // 역순 후 출력
    printf("Output : ");

    while (curr != NULL)
    {
        printf("%d -> ", curr->data);
        curr = curr->next;
    }

    printf("NULL\n");

  
    printf("List Reversed.\n");


    return 0;
}