#define WIN32_LEAN_AND_MEAN             // Windows ヘッダーからほとんど使用されていない部分を除外する
#include "Windows.h"                    // Windows API の機能定義

#include "../include/lib_func.h"

// ノードを初期化
void initialize_node(node* p, int val)
{
	p->pNext = NULL;
	p->pPrev = NULL;
	p->data = val;
}

// リストを初期化
void initialize_list(list* l)
{
	l->header = NULL;
	l->footer = NULL;
}

// 先頭にデータを追加
void push_front(list* l, node* p)
{
	if (!l->header) {
		l->header = p;
		l->footer = p;
		p->pNext = NULL;
		p->pPrev = NULL;
		return;
	}
	
	p->pNext = l->header;
	p->pPrev = NULL;
	l->header->pPrev = p;
	l->header = p;
}

// 末尾にデータを追加
void push_back(list* l, node* p)
{
	if (!l->footer) {
		l->header = p;
		l->footer = p;
		p->pNext = NULL;
		p->pPrev = NULL;
		return;
	}
	
	p->pPrev = l->footer;
	p->pNext = NULL;
	l->footer->pNext = p;
	l->footer = p;
}

// pのノードを削除
void remove_node(list* l, node* p)
{
	if (!p) return;

    if (p == l->header) {
        l->header = p->pNext;
        if (l->header) l->header->pPrev = NULL;
        else l->footer = NULL;
    }
  
    else if (p == l->footer) {
        l->footer = p->pPrev;
        if (l->footer) l->footer->pNext = NULL;
        else l->header = NULL;
    }
    
	else {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }

    p->pNext = NULL;
    p->pPrev = NULL;
}

// pの次のノードを削除
void remove_next(list* l, node* p)
{
	if (!p) return;
	remove_node(l, p->pNext);
}

// pの前のノードを削除
void remove_prev(list* l, node* p)
{
	if (!p) return;
	remove_node(l, p->pPrev);
}

// pの次のノードを取得
node* get_next(list* l, node* p)
{
	if (!p) return NULL;
	return p->pNext;
}

// pの前のノードを取得
node* get_prev(list* l, node* p)
{
	if (!p) return NULL;
	return p->pPrev;
}
