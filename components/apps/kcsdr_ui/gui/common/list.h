/*
 * list.h
 *
 *  Created on: Sep 19, 2017
 *      Author: root
 */

#ifndef GUI_COMMON_LIST_H_
#define GUI_COMMON_LIST_H_

#include <stdbool.h>

struct list_head
{
	struct list_head *next, *prev;
};

typedef struct
{
    bool (*init)(void);
    void (*head_init)(struct list_head *list);
    void (*add)(struct list_head *new, struct list_head *head);
    void (*add_tail)(struct list_head *new, struct list_head *head);
    void (*del)(struct list_head *entry);
    void (*replace)(struct list_head *old, struct list_head *new);
    void (*move)(struct list_head *list, struct list_head *head);
    void (*move_tail)(struct list_head *list, struct list_head *head);
    int (*is_last)(const struct list_head *list, const struct list_head *head);
    int (*is_empty)(const struct list_head *head);
    void (*rotate_left)(struct list_head *head);
    int (*is_singular)(const struct list_head *head);
}listFuncStr;
extern listFuncStr strfunc_list;
extern void list_strInit(void);

#define offsetstr(TYPE, MEMBER)	((size_t)&(((TYPE *)0)->MEMBER))
#define container_of(ptr, type, member) 			\
		((type *)((char *)ptr - offsetstr(type, member)))

/**
 * @brief get the struct for this entry
 * @param ptr -> the &struct list_head pointer
 * @param type -> the type of the struct this is embedded in
 * @param member -> the name of the list_head within the struct
 */
#define list_entry(ptr, type, member)	container_of(ptr, type, member)
/**
 * @brief get the first element from a list
 */
#define list_first_entry(ptr, type, member) list_entry((ptr)->next, type, member)
/**
 * @brief get the last element from a list
 */
#define list_last_entry(ptr, type, member) list_entry((ptr)->prev, type, member)
/**
 * @brief get the first element from a list
 */
#define list_first_entry_or_null(ptr, type, member) \
	(!strfunc_list.is_empty(ptr) ? list_first_entry(ptr, type, member) : NULL)
/**
 * @brief get the next element in list
 */
#define list_next_entry(pos, member) \
	list_entry((pos)->member.next, typeof(*(pos)), member)
/**
 * @brief get the prev element in list
 */
#define list_prev_entry(pos, member) \
	list_entry((pos)->member.prev, typeof(*(pos)), member)
/**
 * @brief iterate over a list
 */
#define list_for_each(pos, head) \
	for(pos = (head)->next; pos != (head); pos = pos->next)
/**
 * @brief iterate over a list backwards
 */
#define list_for_each_prev(pos, head) \
	for(pos = (head)->prev; pos != (head); pos = pos->prev)
/**
 * @brief iterate over list of given type
 * @param pos -> the type * to use as a loop cursor
 * @param head -> the head for you list
 * @param member -> the name of the list_head within the struct
 */
#define list_for_each_entry(pos, head, member) 					\
	for(pos = list_first_entry(head, typeof(*pos), member);	\
	&pos->member != (head);										\
	pos = list_next_entry(pos, member))
/**
 * @brief iterate over list of given type
 * @param pos -> the type * to use as a loop cursor
 * @param head -> the node
 * @param member -> the name of the list_head within the struct
 */
#define list_for_each_entry_now(pos, head, member) 					\
	for(pos = list_entry(head, typeof(*pos), member);				\													\
	&pos->member != (head);											\
	pos = list_next_entry(pos, member))
/**
 * @brief iterate backwards over list of given type
 * @param pos -> the type * to use as a loop cursor
 * @param head -> the head for you list
 * @param member -> the name of the list_head within the struct
 */
#define list_for_each_entry_reverse(pos, head, member) 					\
	for(pos = list_last_entry(head, typeof(*pos), member));	\
	&pos->member != (head);										\
	pos = list_prev_entry(pos, member)
/**
 * @brief prepare a pos entry for use in list_for_each_entry_contunue()
 */
#define list_prepare_entry(pos, head, member)\
	((pos) ? : list_entry(head, typeof(*pos), member))

/**
 * @brief continue iteration over list of given type
 */
#define list_for_each_entry_continue(pos, head, member)			\
	for(pos = list_next_entry(pos, member);						\
		&pos->member != (head);									\
		pos = list_next_entry(pos, member))

/**
 * @brief continue iteration backwards over list of given type
 */
#define list_for_each_entry_continue_reverse(pos, head, member)	\
	for(pos = list_prev_entry(pos, member);						\
		&pos->member != (head);									\
		pos = list_prev_entry(pos, member))
#define list_for_each_entry_from(pos, head, member)				\
		for(; &pos->member != (head); pos = list_next_entry(pos, member))
#endif /* GUI_COMMON_LIST_H_ */

















