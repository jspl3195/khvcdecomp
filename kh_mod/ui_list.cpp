/* ui_list.cpp - UIList */
#include "kh_mod.hpp"

/* ==== 0x00107EA4  (file offset 0x07EA4)  list_get_entry ============================================== */
/* GUESS: name. Entry `index` of a list, or 0 when index is out of range (0x00107ea4-0x00107ec0: cmp r1, #0
   / ldrge r3, [r0] / cmpge r3, r1 / ldrgt r0, [r0, #8] / ldrgt r2, [r0, r1, lsl #2]). Most of its 13
   callers walk a menu's or element's children with it, `while ((child = list_get_entry(list, i)) != 0) ...
   i++`, stopping at the 0 after the last entry. Verified against the binary under emulation (unicorn,
   callees stubbed): 514 cases, the same. */
int32 UIList::getEntry(int32 index)
{
  if (index >= 0 && index < count)
    return entries[index];
  return 0;
}

/* ==== 0x001080C8  (file offset 0x080C8)  list_find_entry ============================================= */
/* GUESS: name. The entry of a list whose id is `id`, or 0 when there is none (0x001080c8-0x00108108: walks
   list->ids, stops at the first match and returns list->entries at that position). Used for a UI element's
   children (ui_element_find_child, ui_element_add_child) and its key map (ui_element_handle_key). Verified
   against the binary under emulation (unicorn, callees stubbed): 3,000 cases, the same. */
int32 UIList::findEntry(int32 id)
{
  int32 entry = 0;
  int32 i;

  for (i = 0; entry == 0 && i < count; i++)
    if (ids[i] == id)
      entry = entries[i];
  return entry;
}

/* ==== 0x001090FC  (file offset 0x090FC)  list_set_entry ============================================== */
/* GUESS: name. Stores `entry` under `id`: replaces the entry when the id is in the list, otherwise appends
   it, first growing both arrays by growBy when they are full (two helper_malloc, copy, two helper_free). A
   0 entry is ignored. Returns the number of entries (screen_stack_open keeps it as the stack's depth).
   Ghidra's -55555 (INTEGER_MINUS_55555) was the search's "not found" marker. Verified against the binary
   under emulation (unicorn, callees stubbed): 1,470 cases, the same. */
int32 UIList::setEntry(int32 id, int32 entry)
{
  int32 *ids;
  int32 *entries;
  int32 i;

  if (entry == 0)
    return count;
  for (i = 0; i < count; i++)
    if (this->ids[i] == id) {
      this->entries[i] = entry;
      return count;
    }
  if (count == capacity) {
    capacity += growBy;
    ids = (int32 *)operator new[](capacity * 4);
    entries = (int32 *)operator new[](capacity * 4);
    for (i = 0; i < count; i++) {
      ids[i] = this->ids[i];
      entries[i] = this->entries[i];
    }
    operator delete[](this->ids);
    operator delete[](this->entries);
    this->ids = ids;
    this->entries = entries;
  }
  this->ids[count] = id;
  this->entries[count] = entry;
  return ++count;
}

/* ==== 0x00109380  (file offset 0x09380)  list_remove_entry =========================================== */
/* GUESS: name. Takes the entry with id `id` out of a list (nothing when it is not there): the entries
   after it move down one place, the count drops by one. The entry itself is not destroyed or freed, and
   the arrays keep their size. Verified against the binary under emulation (unicorn, callees stubbed):
   1,530 cases, the same. */
void UIList::removeEntry(int32 id)
{
  int32 i;

  for (i = 0; i < count && ids[i] != id; i++)
    ;
  if (i >= count)
    return;
  for (i++; i < count; i++) {
    ids[i - 1] = ids[i];
    entries[i - 1] = entries[i];
  }
  count--;
}

/* ==== 0x0010BE6C  (file offset 0x0BE6C)  list_create ================================================= */
/* GUESS: name. A list's constructor: allocates its 0x14 bytes when `list` is 0 (returns 0 when out of
   memory), then two arrays of `capacity` words (the ids and the entries), and starts it empty; it grows by
   `growBy` entries when full (list_set_entry). Every UI element's child list is list_create(0, 16, 16)
   (ui_element_create); the others make the screen stack's two (its screens at +0x34 and its key glyphs at
   +0x40, screen_stack_create), a UI element's key map (+0x60, menu_item_create) and the list at +0x30
   (text_box_create). Verified against the binary under emulation (unicorn, callees stubbed): 3,000 cases,
   the same. */
UIList::UIList(int32 capacity, int32 growBy)   /* 0x14 bytes */
{
  this->capacity = capacity;
  this->growBy = growBy;
  ids = (int32 *)operator new[](capacity << 2);
  entries = (int32 *)operator new[](capacity << 2);
  count = 0;
}

/* ==== 0x0010CDD8  (file offset 0x0CDD8)  list_destroy ================================================ */
/* GUESS: name. A list's destructor (list_create's counterpart): frees its two arrays, not what the entries
   point to (their owners destroy those first), and the list itself when `freeIt` is set (the binary's tail
   jump to helper_free at 0x0010ce00). Verified against the binary under emulation (unicorn, callees
   stubbed): 3,000 cases, the same. */
UIList::~UIList()
{
  operator delete[](ids);
  operator delete[](entries);
}

