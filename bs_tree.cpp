#include "bs_tree.h"
#include <list>
#include <iostream>

using namespace std;

/*
 * constructor/destructor
 */
bs_tree::bs_tree()
{ /*<<<*/
/*
 * create T_nil element
 */
  T_nil = new bs_tree_node();
  T_nil->p = T_nil;
  T_nil->left = T_nil;
  T_nil->right = T_nil;

/*
 * root of bs tree
 */
  T_root = T_nil;
} /*>>>*/

bs_tree::~bs_tree()
{ /*<<<*/
/*
 * delete nil element and all other allocated nodes
 */
  remove_all(T_root);

  delete T_nil;
} /*>>>*/


void bs_tree::insert(int key, bs_tree_i_info& t_info)
{ /*<<<*/
/*
 * wrapper around insert
 * -> inserts node
 */
  bs_tree_node* z;

  z = new bs_tree_node;
  z->key = key;

  insert(z, t_info);
    
} /*>>>*/

void bs_tree::insert(bs_tree_node* z, bs_tree_i_info& t_info)
{ /*<<<*/
/*
 * binary tree type insert
 * -> search position, insert new node
 * -> fix properties after insert
 */
  bs_tree_node* x;
  bs_tree_node* y;

  y = T_nil;
  x = T_root;
  while (x != T_nil)
    {
      y = x;

      if (z->key < x->key){
        x = x->left;}
      else if (z->key > x->key){
        x = x->right;}
      else{
        t_info.i_duplicate++;                                                   // Increment duplicate value
        delete z;                                                               // Delete the duplicate node, ensures no insertion of duplicate values
        return;                                                                 // Return without continuing with the insertion
      }
        
    }
    
  z->p = y;
  if (y == T_nil)
    T_root = z;
  else
    {
      if (z->key < y->key)
        y->left = z;
      else
          y->right = z;
    }

  z->left = T_nil;
  z->right = T_nil;

} /*>>>*/

void bs_tree::remove_all(bs_tree_node* x)
{ /*<<<*/
/*
 * recursively remove all tree elements
 */
  if (x != T_nil)
    {
      remove_all(x->left);
      remove_all(x->right);

      delete x;
    }
} /*>>>*/

// TODO: modified inorder tree walk method to save the
// sorted numbers in the first argument: int* array.

// question 2
int bs_tree::convert(int* array, int n)
{ /*<<<*/
/*
 * sorts array using bs_tree
 * returns count (equivalent to n') which is the number of sorted, non-repeat keys in the array
 */
    
    //Create bs_tree, t_info, and count
    bs_tree conversion_tree;
    bs_tree_i_info t_info;
    int count = 0;
    
    for (int i = 0; i < n; i++){
        conversion_tree.insert(array[i], t_info);                                       //Loop through array to insert into the conversion_tree
    }
    
    //In-Order Traversal, Iterative
    //Stores ordered rh_tree elements back into original array
    
    bs_tree_node* current = conversion_tree.T_root;                                     //Set current node under consideration to root of rh_tree
    int* keyStack = new int[n];                                                         //Create stack to store keys of bs_tree_node during traversal
    int index = -1;                                                                     //Create index for the top of the stack
    
    while (current != conversion_tree.T_nil || index >= 0) {                            //While not at the nil leaf or while the stack is not empty, continue
        
        while (current != conversion_tree.T_nil) {                                      //While not at the nil leaf, go as left as possible
            keyStack[++index] = current->key;                                           //Add the current node's key to the stack
            current = current->left;                                                    //Update current node by going left
        }
        
        if (index >= 0) {                                                               //When left most leaf reached
            array[count] = keyStack[index--];                                           //Place the top element of keyStack into array using count as index
            count++;                                                                    //Iterate count
        }
        
        current = current->right;                                                       //Move to the right subtrees
        
    }
    
    //Return 'count,' which represents n' elements
    return count;
    
}


