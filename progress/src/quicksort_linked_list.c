extern s32 (*gListSortCompareFunc)(s32 *, s32 *);
/**
 * Recursive quicksort of a singly-linked list whose nodes link through their first word, ordered by
 * the comparator in gListSortCompareFunc (negative means first argument sorts first). Picks a pivot
 * (the head, or the first later node that compares unequal to it), partitions nodes into less-than and
 * greater-or-equal lists, sorts both recursively, and appends the less list after the greater-or-equal
 * list. Returns the new head; called through a pointer/table with no direct callers found.
 */
s32 *quicksort_linked_list(s32 *head)
{
  s32 *headNode;
  s32 *currentNode;
  s32 *pivot;
  s32 *greaterList;
  s32 *lessList;
  s32 *nextNode;
  s32 compareResult;
  headNode = head;
  currentNode = head;
  for (;;)
  {
    currentNode = (s32 *) (*currentNode);
    if (currentNode == NULL)
    {
      return headNode;
    }
    compareResult = gListSortCompareFunc(headNode, currentNode);
    if (compareResult != 0)
    {
      break;
    }
  }
  pivot = headNode;
  if (compareResult > 0)
  {
    pivot = currentNode;
  }
  do { lessList = NULL; greaterList = NULL; currentNode = headNode; while (currentNode != NULL) { nextNode = (s32 *) (*currentNode); if (gListSortCompareFunc(pivot, currentNode) < 0) { *currentNode = (s32) lessList; lessList = currentNode; } else { *currentNode = (s32) greaterList; greaterList = currentNode; } currentNode = nextNode; } greaterList = quicksort_linked_list(greaterList); lessList = quicksort_linked_list(lessList); currentNode = greaterList; if ((*greaterList) != 0) { do { currentNode = (s32 *) (*currentNode); } while ((*currentNode) != 0); } *currentNode = (s32) lessList; return greaterList; } while (0);
}

