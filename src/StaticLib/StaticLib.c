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
	p->pPrev = NULL;        // 新しい先頭なので前はNULL
	p->pNext = l->header;   // 今の先頭を次にする

	if (l->header != NULL) {
		l->header->pPrev = p; // 旧先頭の前を更新
	}
	else {
		l->footer = p;        // リストが空なら末尾も更新
	}

	l->header = p;          // 更新

}

// 末尾にデータを追加
void push_back(list* l, node* p)
{
	p->pNext = NULL;        // 新しい末尾なので次はNULL
	p->pPrev = l->footer;   // 今の末尾を前にする

	if (l->footer != NULL) {
		l->footer->pNext = p; // 旧末尾の次を更新
	}
	else {
		l->header = p;        // リストが空なら先頭も更新
	}

	l->footer = p;          // 更新

}

// pのノードを削除
void remove_node(list* l, node* p)
{
	if (p == NULL) return;

	
	if (p->pPrev != NULL) {//前があれば繋ぎなおう
		p->pPrev->pNext = p->pNext;
	}
	else {
		l->header = p->pNext; // 先頭ならheader更新
	}

	if (p->pNext != NULL) {//次があれば繋ぎなおす
		p->pNext->pPrev = p->pPrev;
	}
	else {
		l->footer = p->pPrev; // 末尾ならfooter更新
	}

}

// pの次のノードを削除
void remove_next(list* l, node* p)
{
	if (p == NULL || p->pNext == NULL) return;
	node* n =p->pNext;
	
	p->pNext = n->pNext;
	if (n->pNext) {//prevと同じ流れ
		n->pNext->pPrev = p;
	}
	else {
		l->footer =p;
	}

}

// pの前のノードを削除
void remove_prev(list* l, node* p)
{
	if (p == NULL || p->pPrev == NULL) return;
	node* n = p->pPrev;

	p->pPrev = n->pPrev;

	if (n->pPrev) {//nの前にノードがあるか
		n->pPrev->pNext = p;//ある：nの前のノードのNextをpに繋ぎなおす
	}
	else {
		l->header = p;//ない：nが先頭ってことになるから新しい先頭のpを入れる
	}


}


// pの次のノードを取得
node* get_next(list* l, node* p)
{
	if (!p) return NULL;
	return p->pNext;

	return NULL;
}

// pの前のノードを取得
node* get_prev(list* l, node* p)
{
	if (!p) return NULL;
	return p->pPrev;

	return NULL;
}
