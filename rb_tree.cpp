
#include "rb_tree.h"
#include <list>
#include <iostream>

using namespace std;

/*
 * constructor/destructor
 */
rb_tree::rb_tree()
{ /*<<<*/
/*
 * create T_nil element
 */
  T_nil = new rb_tree_node();
  T_nil->color = RB_BLACK;
  T_nil->p = T_nil;
  T_nil->left = T_nil;
  T_nil->right = T_nil;

/*
 * root of rb tree
 */
  T_root = T_nil;
} /*>>>*/

rb_tree::~rb_tree()
{ /*<<<*/
/*
 * delete nil element and all other allocated nodes
 */
  remove_all(T_root);

  delete T_nil;
} /*>>>*/


void rb_tree::insert(int key, rb_tree_i_info& t_info)
{ /*<<<*/
/*
 * wrapper around insert
 * -> creates black node with key
 * -> inserts node
 */
  rb_tree_node* z;

  z = new rb_tree_node;
  z->color = RB_BLACK;
  z->key = key;

  insert(z, t_info);
    
} /*>>>*/

void rb_tree::insert(rb_tree_node* z, rb_tree_i_info& t_info)
{ /*<<<*/
/*
 * binary tree type insert
 * -> search position, insert new node
 * -> always inserted as a leaf node
 * -> fix properties after insert
 */
  rb_tree_node* x;
  rb_tree_node* y;
 
  y = T_nil;                                                                    // Initialize y as nil
  x = T_root;                                                                   // Initialize x as the root
  while (x != T_nil)
    {
      y = x;                                                                    //Updates y to current node under conisderation

    if (z->key < x->key){
        x = x->left;}                                                           //Move to the left susbtree if insertion node is less than current node
    else if (z->key > x->key){
        x = x->right;}                                                          //Move to the right susbtree if insertion node is more than current node
    else {
        t_info.i_duplicate++;                                                   // Increment count of duplicate values in t_info
        delete z;                                                               // Delete the duplicate node, ensures no insertion of duplicate values
        return;                                                                 // Return without continuing with the insertion
    }
        
    }

  z->p = y;                                                                     //Set y to be the parent of z
  if (y == T_nil)
    T_root = z;                                                                 //The tree is empty. Set Z as the root.
  else
    {
      if (z->key < y->key)                                                      //Set as parent's left child if less than parent's value
        y->left = z;
      else
          y->right = z;                                                         //Set as parent's right child if more than parent's value
    }

  z->left = T_nil;                                                              //Set z's left to nil
  z->right = T_nil;                                                             //Set z's right to nil
  z->color = RB_RED;                                                            //Set z's color to red

/*
 * after binary tree type insert we need to fix RB tree properties
 * -> update the info file
 */
  insert_fixup(z, t_info);

} /*>>>*/

void rb_tree::insert_fixup(rb_tree_node*& z, rb_tree_i_info& t_info)
{
    rb_tree_node* y;

    while (z->p->color == RB_RED)                                               // While parent of the current node is red, fix RB tree properties
    {

        if (z->p == z->p->p->left)                                              // Check if the current node's parent is the left child
        {
            y = z->p->p->right;                                                 // Set y as the right uncle of the current

            if (y->color == RB_RED)                                             // CASE 1: Both parent and uncle are red
            {
                z->p->color = RB_BLACK;                                         // Set the parent's color to black
                y->color = RB_BLACK;                                            // Set the uncle's color to black
                z->p->p->color = RB_RED;                                        // Set the grandparent's color to red
                z = z->p->p;                                                    // Move to the grandparent
                t_info.i_case_1++;                                              // Increment the count of case 1 occurrences in t_info
            }
            else
            {
                if (z == z->p->right)                                           // CASE 2: Parent is red. Uncle is black. Current node is the right child.
                {
                    z = z->p;                                                   // Move to the parent
                    left_rotate(z);                                             // Rotate left
                    t_info.i_case_2++;                                          // Increment the count of case 2 occurrences in t_info
                    t_info.i_left_rotate++;                                     // Increment the count of left rotates in t_info
                }
                                                                                // CASE 3: Parent is red. Uncle is black. Current node is the left child.
                z->p->color = RB_BLACK;                                         // Set the parent's color to black.
                z->p->p->color = RB_RED;                                        // Set the grandparent's color to red.
                right_rotate(z->p->p);                                          // Rotate right.
                t_info.i_case_3++;                                              // Increment the count of case 3 occurrences in t_info
                t_info.i_right_rotate++;                                        // Increment the count of right rotates in t_info
            }
        }
        else // If the current node's parent is a right child
        {
            y = z->p->p->left; // Set y as the left uncle of the current

            if (y->color == RB_RED)                                             // CASE 1: Both parent and uncle are red.
            {
                z->p->color = RB_BLACK;                                         // Set the parent's color to black.
                y->color = RB_BLACK;                                            // Set the uncle's color to black.
                z->p->p->color = RB_RED;                                        // Set the grandparent to red.
                z = z->p->p;                                                    // Move to the grandparent.
                t_info.i_case_1++;                                              // Increment the count of case 1 occurrences in t_info.
            }
            else
            {
                if (z == z->p->left)                                            // CASE 2: Parent is red. Uncle is black. Current node is the left child.
                {
                    z = z->p;                                                   // Move to the parent
                    right_rotate(z);                                            // Right rotate.
                    t_info.i_case_2++;                                          // Increment the count of case 2 occurrences in t_info.
                    t_info.i_right_rotate++;                                    // Increment the count of right rotates in t_info.
                }

                z->p->color = RB_BLACK;                                         // Case 3: Parent is red. Uncle is black. Current node is the right child.
                z->p->p->color = RB_RED;                                        // Set the grandparent color to red.
                left_rotate(z->p->p);                                           // Left rotate.
                t_info.i_case_3++;                                              // Increment the count of case 3 occurrences in t_info.
                t_info.i_left_rotate++;                                         // Increment the count of left rotates in t_info.
            }
        }
    }

    T_root->color = RB_BLACK; // Set the root color to black.
}

void rb_tree::left_rotate(rb_tree_node* x)
{ /*<<<*/
/*
 * rotate left -> see book/slides
 */
  rb_tree_node* y;

  y = x->right;                                                                    // set y
  x->right = y->left;                                                            // turn y's left subtree into x's right subtree
  if (y->left != T_nil)
    y->left->p = x;

  y->p = x->p;                                                                    // link x's parent to y
  if (x->p == T_nil)
    T_root = y;
  else
    {
      if (x == x->p->left)
    x->p->left = y;
      else
    x->p->right = y;
    }

  y->left = x;                                                                    // put x on y's left
  x->p = y;
} /*>>>*/

void rb_tree::right_rotate(rb_tree_node* x)
{ /*<<<*/
/*
 * rotate right -> see book/slides
 */
  rb_tree_node* y;

  y = x->left;                                                                    // set y
  x->left = y->right;                                                            // turn y's right subtree into x's left subtree
  if (y->right != T_nil)
    y->right->p = x;

  y->p = x->p;                                                                    // link x's parent to y
  if (x->p == T_nil)
    T_root = y;
  else
    {
      if (x == x->p->right)
    x->p->right = y;
      else
    x->p->left = y;
    }

  y->right = x;                                                                    // put x on y's right
  x->p = y;
} /*>>>*/

void rb_tree::inorder_output(rb_tree_node* x, int level)
{ /*<<<*/
/*
 * in order walk through binary tree
 * -> see book or slides
 */
  if (x != T_nil)
    {
      inorder_output(x->left, level+1);
      cout << "(" << x->key << "," << level << ","
       << ((x->color == RB_RED) ? "R" : "B") << ")" << endl;
      inorder_output(x->right, level+1);
    }
} /*>>>*/

void rb_tree::output(rb_tree_node* x, int r_level)
{ /*<<<*/
/*
 * some structured output
 */
  list< pair<rb_tree_node*,int> > l_nodes;
  pair<rb_tree_node*,int> c_node;
  int c_level;

  c_level = r_level;
  l_nodes.insert(l_nodes.end(), pair<rb_tree_node*,int>(x, r_level));

  while (!l_nodes.empty())
    {
      c_node = *(l_nodes.begin());

      if (c_level < c_node.second)
    {
      cout << endl;
      c_level = c_node.second;
    }

      cout << "(" << c_node.first->key << ","
       << ((c_node.first->color == RB_RED) ? "R" : "B");

      if (c_node.first->p == T_nil)
    cout << ",ROOT) ";
      else
        cout << ",P:" << c_node.first->p->key << ") ";

      if (c_node.first->left != T_nil)
    l_nodes.insert(l_nodes.end(), pair<rb_tree_node*,int>(c_node.first->left,
                                  c_node.second+1));
      if (c_node.first->right != T_nil)
    l_nodes.insert(l_nodes.end(), pair<rb_tree_node*,int>(c_node.first->right,
                                  c_node.second+1));
      l_nodes.erase(l_nodes.begin());
    }

  cout << endl;
} /*>>>*/

void rb_tree::remove_all(rb_tree_node* x)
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


// question 2
int rb_tree::convert(int* array, int n){ /*<<<*/
/*
 * sorts array using rb_tree
 * returns count (equivalent to n') which is the number of sorted, non-repeat keys in the array
 */
    
    //Create rb_tree, t_info, and count
    rb_tree conversion_tree;
    rb_tree_i_info t_info;
    int count = 0;
    
    for (int i = 0; i < n; i++){
        conversion_tree.insert(array[i], t_info);                                       //Loop through array to insert into the conversion_tree
    }
    
    //In-Order Traversal, Iterative
    //Stores ordered rh_tree elements back into original array
    
    rb_tree_node* current = conversion_tree.T_root;                                     //Set current node under consideration to root of rh_tree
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

//question 4
int rb_tree::check_black_height(rb_tree_node* x)
{
  
   if (x == T_nil) {                                                                        // If current node is T_nil, return 1 (reached the nil leaf node)
       return 1;
   }

   int left_height = check_black_height(x->left);                                           // Recursively compute the black_height of the left sub_tree
   int right_height = check_black_height(x->right);                                         // Recursively compute the black height of the right sub_tree

   if (left_height != right_height) {                                                       // Confirm the black height is same throughout rb_tree (a rule)
       cout << "The black heights of the left and right subtrees are not the same." << endl;
   }

   if (x->color == RB_BLACK) {                                                              //Check if current node is black
       return left_height + 1;                                                              //If black, incrememnt and then return the subtree's black count
   } else {
       return left_height;                                                                  //Else only return the subtree's black count
   }
    
}

