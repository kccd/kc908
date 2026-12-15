/*
 * list.c
 *
 *  Created on: Sep 19, 2017
 *      Author: root
 */

#include "list.h"

listFuncStr strfunc_list;

static void list_head_init(struct list_head *list)
{
	list->next = list;
	list->prev = list;
}
/**
 * @brief insert a new entry between two known consecutive entries  //在两个已知连续条目之间插入一个新条目
 */
static void __list_add(struct list_head *new,
					   struct list_head *prev,
					   struct list_head *next)
{
	next->prev = new;
	new->next = next;
	new->prev = prev;
	prev->next = new;
}
/**
 * @brief insert a new entry after the specified head  //在指定的头后插入新条目
 */
static void list_add(struct list_head *new, struct list_head *head)
{
	__list_add(new, head, head->next);
}
/**
 * @brief insert a new entry before the specified head  //在指定的头部之前插入一个新的条目
 */
static void list_add_tail(struct list_head *new, struct list_head *head)
{
	__list_add(new, head->prev, head);
}
/**
 * @brief delete a list between prev and next
 */
static void __list_del(struct list_head *prev, struct list_head *next)
{
	next->prev = prev;
	prev->next = next;
}
/**
 * @brief delete entry from list
 */
static void __list_del_entry(struct list_head *entry)
{
	__list_del(entry->prev, entry->next);
}
static void list_del(struct list_head *entry)
{
	__list_del_entry(entry);
}
static void list_replace(struct list_head *old, struct list_head *new)
{
	new->next = old->next;
	new->next->prev = new;
	new->prev = old->prev;
	new->prev->next = new;
	list_head_init(old);
}
/**
 * @brief delete from one list and add as another's head
 */
static void list_move(struct list_head *list, struct list_head *head)
{
	__list_del_entry(list);
	list_add(list, head);
}
/**
 * @brief delete from one list and add as another's tail
 */
static void list_move_tail(struct list_head *list, struct list_head *head)
{
	__list_del_entry(list);
	list_add_tail(list, head);
}
/**
 * @brief tests whether @list is the last entry in list @head
 */
static int list_is_last(const struct list_head *list, const struct list_head *head)
{
	return list->next == head;
}
/**
 * @brirf tests whether a list is empty
 */
static int list_empty(const struct list_head *head)
{
	return head->next == head;
}
/**
 * @brief rotate the list to the left
 */
static void list_rotate_left(struct list_head *head)
{
	struct list_head *first;
	if(!list_empty(head))
	{
		first = head->next;
		list_move_tail(first, head);
	}
}
/**
 * @brief tests whether a list has just one entry
 */
static int list_is_singular(const struct list_head *head)
{
	return !list_empty(head) && (head->next == head->prev);
}


bool list_init(void)
{
	bool b_return = true;

	return b_return;
}

void list_strInit(void)
{
	strfunc_list.init = list_init;
	strfunc_list.head_init = list_head_init;  //为已有的头添加内容
	strfunc_list.add = list_add;            //在指定的头后插入新条目
	strfunc_list.add_tail = list_add_tail;  //在指定的头之前添加一个新条目
	strfunc_list.del = list_del;          //从列表中删除条目
	strfunc_list.replace = list_replace;   //更换条目
	strfunc_list.move = list_move;       //从一个列表中删除，并添加另一个的头
	strfunc_list.move_tail = list_move_tail;  //从一个列表中删除，并在列表之前添加一个新条目
	strfunc_list.is_last = list_is_last;
	strfunc_list.is_empty = list_empty;  //测试列表是不是空
	strfunc_list.rotate_left = list_rotate_left; //将列表向左旋转
	strfunc_list.is_singular = list_is_singular;  //检查列表是否只有一个条目
}








