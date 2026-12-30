# 迷你訂單管理系統 (Mini Order Management System)

## 程式功能
以 C 語言實作簡易電商訂單管理流程，支援新增訂單、依金額由高到低排序、依先進先出（FIFO）順序出貨，以及檢視目前訂單列表。

## 使用的資料結構與概念
1. **Linked List（鏈結串列）**：動態儲存所有訂單資料，並支援出貨後移除節點。
2. **Queue（佇列，底層使用 Array 陣列實作環狀佇列）**：管理待出貨訂單，確保先下單先處理。
3. **Sorting（排序演算法，Bubble Sort）**：依訂單金額由高到低排列，方便檢視高價訂單。

## 編譯與執行
```bash
gcc -Wall -Wextra -o order_system order_system.c
./order_system
