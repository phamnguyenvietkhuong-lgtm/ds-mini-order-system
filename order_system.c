#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE 50

typedef struct Order {
    int id;
    char item[50];
    int price;
    struct Order *next;
} Order;

typedef struct {
    Order *data[MAX_QUEUE];
    int front;
    int rear;
    int count;
} OrderQueue;

void initQueue(OrderQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

int isQueueEmpty(OrderQueue *q) {
    return q->count == 0;
}

int isQueueFull(OrderQueue *q) {
    return q->count == MAX_QUEUE;
}

void enqueue(OrderQueue *q, Order *order) {
    if (isQueueFull(q)) {
        printf("佇列已滿，無法加入待處理訂單！\n");
        return;
    }
    q->rear = (q->rear + 1) % MAX_QUEUE;
    q->data[q->rear] = order;
    q->count++;
}

Order *dequeue(OrderQueue *q) {
    if (isQueueEmpty(q)) {
        return NULL;
    }
    Order *order = q->data[q->front];
    q->front = (q->front + 1) % MAX_QUEUE;
    q->count--;
    return order;
}

int removeFromList(Order **head, int id) {
    Order *curr = *head;
    Order *prev = NULL;
    while (curr != NULL && curr->id != id) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) return 0;
    if (prev == NULL) {
        *head = curr->next;
    } else {
        prev->next = curr->next;
    }
    return 1;
}

Order *addOrder(Order **head, OrderQueue *q, int id, const char *item, int price) {
    Order *newOrder = (Order *)malloc(sizeof(Order));
    if (newOrder == NULL) {
        printf("記憶體配置失敗！\n");
        return NULL;
    }
    newOrder->id = id;
    strncpy(newOrder->item, item, sizeof(newOrder->item) - 1);
    newOrder->item[sizeof(newOrder->item) - 1] = '\0';
    newOrder->price = price;
    newOrder->next = *head;
    *head = newOrder;

    enqueue(q, newOrder);
    return newOrder;
}

void printList(Order *head) {
    if (head == NULL) {
        printf("目前沒有訂單。\n");
        return;
    }
    printf("\n--- 訂單列表 (Linked List) ---\n");
    Order *curr = head;
    while (curr != NULL) {
        printf("訂單 #%d | 商品: %s | 金額: %d\n", curr->id, curr->item, curr->price);
        curr = curr->next;
    }
}

void sortByPriceDesc(Order *head) {
    if (head == NULL) return;
    int swapped;
    Order *ptr;
    Order *lptr = NULL;

    do {
        swapped = 0;
        ptr = head;
        while (ptr->next != lptr) {
            if (ptr->price < ptr->next->price) {
                int tmpId = ptr->id;
                int tmpPrice = ptr->price;
                char tmpItem[50];
                strcpy(tmpItem, ptr->item);

                ptr->id = ptr->next->id;
                ptr->price = ptr->next->price;
                strcpy(ptr->item, ptr->next->item);

                ptr->next->id = tmpId;
                ptr->next->price = tmpPrice;
                strcpy(ptr->next->item, tmpItem);
                swapped = 1;
            }
            ptr = ptr->next;
        }
        lptr = ptr;
    } while (swapped);
}

void freeAll(Order *head) {
    Order *curr = head;
    while (curr != NULL) {
        Order *next = curr->next;
        free(curr);
        curr = next;
    }
}

int main(void) {
    Order *orderList = NULL;
    OrderQueue pendingQueue;
    initQueue(&pendingQueue);

    int choice;
    int nextId = 1;

    while (1) {
        printf("\n=== 迷你訂單管理系統 ===\n");
        printf("1. 新增訂單\n");
        printf("2. 依金額由高到低排序並顯示\n");
        printf("3. 出貨下一筆待處理訂單 (Queue)\n");
        printf("4. 顯示所有訂單\n");
        printf("0. 離開\n");
        printf("請選擇: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) {
            char item[50];
            int price;
            printf("輸入商品名稱 (無空白): ");
            scanf("%49s", item);
            printf("輸入金額: ");
            scanf("%d", &price);
            addOrder(&orderList, &pendingQueue, nextId++, item, price);
            printf("已新增訂單 #%d\n", nextId - 1);
        } else if (choice == 2) {
            sortByPriceDesc(orderList);
            printList(orderList);
        } else if (choice == 3) {
            Order *done = dequeue(&pendingQueue);
            if (done == NULL) {
                printf("沒有待處理的訂單。\n");
            } else {
                printf("已出貨訂單 #%d (%s, %d 元)\n", done->id, done->item, done->price);
                removeFromList(&orderList, done->id);
                free(done);
            }
        } else if (choice == 4) {
            printList(orderList);
        } else if (choice == 0) {
            break;
        } else {
            printf("無效的選項。\n");
        }
    }

    freeAll(orderList);
    return 0;
}
