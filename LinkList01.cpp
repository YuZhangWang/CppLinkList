/***********************************
 @author: YuZhangWang
 @date: 2022/6/18 15:24:47
 @link: https://www.yuzhang.wang/
***********************************/
#include <iostream>  // p：工作指针  s：待插入

using namespace std;

// 定义链表结点
typedef struct ListNode
{
    int Data;
    ListNode* Next;
} ListNode;

class LinkedList
{
public:
    ListNode* Head;

    LinkedList();

    void Creatlist(int N);  // 尾插法建立链表
    void DeleteAll(int X);  // 删除所有值相同的元素
    void Print();

    void Turn();                                     // 倒置链表
    void Split(ListNode*& Hb);                       // 分离奇偶数
    ListNode* Midnode();                             // 中间节点
    void Insertx(int X);                             // 有序表插入
    void Rangedelete(int Min, int ResourceMaximum);  // 范围删除
    void Union(ListNode*& Pb);                       // 交集
    void Combine(ListNode*& Pb);                     // 并集
};

LinkedList::LinkedList()
{
    Head = new ListNode;
    Head->Next = NULL;
}

// 尾插法建立链表
void LinkedList::Creatlist(int N)
{
    ListNode* R = Head;  /// r始终指向终端节点
    for (int I = 0; I < N; I++)
    {
        ListNode* P = new ListNode;
        cin >> P->Data;
        R->Next = P;
        R = P;
    }
    R->Next = NULL;  /// 最后一个节点指针域为空
}

void LinkedList::Print()
{
    ListNode* P = Head->Next;
    while (P)
    {
        cout << P->Data << ' ';
        P = P->Next;
    }
    cout << endl;
}

// 删除所有值相同的元素
void LinkedList::DeleteAll(int X)
{
    ListNode* P = Head;
    ListNode* Pr = Head->Next;
    while (P != NULL)
    {
        if (P->Data == X)
        {                        /// 相等，删除x; pr是p的前驱指针。
            Pr->Next = P->Next;  /// 删去值为x的节点。改变前后指针域。
            P = P->Next;
        }
        else
        {
            Pr = P;  /// 不相等，pr和p一起移动，
            P = P->Next;
        }
    }
}

// 倒置链表
void LinkedList::Turn()
{
    ListNode* P = Head->Next;
    if (!P || !P->Next)
    {
        return;
    }
    ListNode *Qr = P->Next, *Q;
    P->Next = NULL;
    while (Qr->Next)
    {
        Q = Qr->Next;
        Qr->Next = P;
        P = Qr;
        Qr = Q;
    }
    Qr->Next = P;
    Head->Next = Qr;
}

// 分离奇偶数
void LinkedList::Split(ListNode*& Hb)
{
    Hb = new ListNode;
    Hb->Next = NULL;
    ListNode *Par = Head, *Pa = Head->Next, *Pb, *Pbr = Hb;
    while (Pa)
    {
        if (Pa->Data % 2 == 0)
        {
            Par = Pa;
            Pa = Pa->Next;
        }
        else
        {
            Pb = new ListNode;
            Pb->Data = Pa->Data;
            // pb->next = hb->next;
            Pbr->Next = Pb;
            Pbr = Pb;
            Pb = Pb->Next;
            //`hb ->next = pb;
            Par->Next = Pa->Next;
            delete Pa;
            Pa = Par->Next;
        }
    }
    Pbr->Next = NULL;
}

// 中间节点
ListNode* LinkedList::Midnode()
{
    ListNode *A1 = Head->Next, *A2;
    if (A1 == NULL || A1->Next == NULL)
    {
        return A1;
    }
    A2 = A1->Next;
    while (A2 && A2->Next)
    {
        A1 = A1->Next;
        A2 = A2->Next->Next;
    }
    return A1;
}

// 有序表插入
void LinkedList::Insertx(int X)
{
    ListNode *Pr = Head, *P = Head->Next;
    while (P && P->Data < X)
    {
        Pr = P;
        P = P->Next;
    }
    ListNode* S = new ListNode;
    S->Data = X;
    S->Next = P;
    Pr->Next = S;
}

// 范围删除
void LinkedList::Rangedelete(int Min, int ResourceMaximum)
{
    ListNode *Pr = Head, *P = Head->Next;
    while (P && P->Data <= Min)
    {
        Pr = P;
        P = P->Next;
    }
    while (P && P->Data < ResourceMaximum)
    {
        Pr->Next = P->Next;
        delete P;
        P = Pr->Next;
    }
}

// 交集
void LinkedList::Union(ListNode*& Pb)
{
    ListNode *Pa = Head->Next, *Par = Head, *Q;
    while (Pa && Pb)
    {
        if (Pa->Data == Pb->Data)
        {
            Par->Next = Pa;
            Par = Pa;
            Pa = Pa->Next;
            Q = Pb;
            Pb = Pb->Next;
            delete Q;
        }
        else if (Pa->Data < Pb->Data)
        {
            Q = Pa;
            Pa = Pa->Next;
            delete Q;
        }
        else
        {
            Q = Pb;
            Pb = Pb->Next;
            delete Q;
        }
    }

    while (Pa)  // 释放a中不是交集元素
    {
        Q = Pa;
        Pa = Pa->Next;
        delete Q;
    }

    while (Pb)  // 释放b中不是交集元素
    {
        Q = Pb;
        Pb = Pb->Next;
        delete Q;
    }
    Par->Next = NULL;
    // delete pb;
}

// 并集
void LinkedList::Combine(ListNode*& Pb)
{
    ListNode* Pa = Head->Next;
    ListNode *Pc = Head, *Q;
    while (Pa && Pb)
    {
        if (Pa->Data == Pb->Data)
        {
            Pc->Next = Pa;
            Pc = Pa;
            Pa = Pa->Next;
            Q = Pb;
            Pb = Pb->Next;
            delete Q;
        }
        else if (Pa->Data < Pb->Data)
        {
            Pc->Next = Pa;
            Pc = Pa;
            Pa = Pa->Next;
        }
        else
        {
            Pc->Next = Pb;
            Pc = Pb;
            Pb = Pb->Next;
        }
    }
    Pc->Next = Pa ? Pa : Pb;
}

int main()
{
    int N;
    LinkedList L1;
    cout << "请输入list1链表长度:";
    cin >> N;
    cout << "请为list1输入有序递增元素:";
    L1.Creatlist(N);

    cout << "中心节点为:" << L1.Midnode() << endl;
    cout << "插入元素5后的list1:";
    L1.Insertx(5);
    L1.Print();
    cout << "删除所有值为5元素的list1:";
    L1.DeleteAll(5);
    L1.Print();
    cout << "删除值1-5之间的元素的list1:";
    L1.Rangedelete(1, 5);
    L1.Print();
    cout << "list1逆序后的的list1:";
    L1.Turn();
    L1.Print();
    return 0;
}