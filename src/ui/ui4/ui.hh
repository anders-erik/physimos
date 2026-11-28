#pragma once


#include "lib/bitmap.hh"
#include "lib/llist.hh"
#include "lib/arr.hh"
#include "lib/str.hh"

#include "math/vecmat.hh"

#include "io/hid/input.hh"

#include "ui_node.hh"
#include "ui_event.hh"
#include "ui_font_bitmap.hh"
#include "ui_allocator.hh"



#define FONT_SIZE_PX 30

struct UI
{
    UINode root;
    UIAllocator allocator;
    d2 current_pointer_pos = {0.0, 0.0};
    UINode* current_hover_target = nullptr; // used to track when the pointer enters a new UINode
    UINode* current_grab_target = nullptr; // the node that returned the most recent mouse grab callback return, and not yet returned a release
    // UINode* current_keyboard_target = &root; // the node that is currently recieving keyboard input
    UINode* current_keyboard_target = nullptr; // the node that is currently recieving keyboard input

    /** Appends a new node to the provided parent node. Returns new node. */
    UINode* new_node(UINode* _parent);
    /** Recursively deletes all descendants from the allocator. Leaves the current node unchanged. */
    void delete_node_descendants(UINode* _node);
    /** Update the internal state of the ui based on user input.
        The data field will be passed to the callbacks. */
    void process_user_input(HID::Input _user_input, void* _data);
    /* Returns nullptr when no match is found*/
    UINode* get_element_at_pos(d2 _pointer_pos);
    /* Requery the UI tree for current target */
    UINode* get_current_pointer_target();

private:

    bool contains_pointer(UINode* _node);
    /* Returns the matched child. If there is no match the provided parent node is returned instead. */
    UINode* search_tree(UINode* _node);
};






template <typename T>
struct TreeNode
{
    T value;
    TreeNode<T>* parent = nullptr;

    Arr<TreeNode<T>*> nodes;

    bool is_root() { return parent == nullptr ? true : false;   }
    bool is_leaf() { return nodes.count == 0 ? true : false;    }

};


namespace UI4
{

#define UI4_FONT_HEIGHT 23
#define UI4_FONT_WIDTH  12



struct Size
{
    static i2 get(Str str)
    {
        return i2{UI4_FONT_WIDTH * str.size(), UI4_FONT_HEIGHT};
    };


    static i2 get(float _float)
    {
        int decimals = 2;
        int digits_count = Str::SI(((uint)_float)).size();
        int size_x = (digits_count + decimals + 1) * UI4_FONT_WIDTH;
        int size_y = UI4_FONT_HEIGHT;
        return i2{size_x, size_y};
    };


    static i2 get(i32 _i32)
    {
        int digits_count = Str::SI(((uint)_i32)).size();
        int size_x = (digits_count) * UI4_FONT_WIDTH;
        int size_y = UI4_FONT_HEIGHT;
        return i2{size_x, size_y};
    };

    static i2 get(u32 _u32)
    {
        int digits_count = Str::SI(((uint)_u32)).size();
        int size_x = (digits_count) * UI4_FONT_WIDTH;
        int size_y = UI4_FONT_HEIGHT;
        return i2{size_x, size_y};
    };

};
// namespace Size
// {
    
//     // #define f2 {font_height*font_width*5, font_height*font_width*5};
// };


template <typename T>
struct Area
{
    
};

struct RenderBox
{

};


/* Generated Tree structure to be passed to the renderer */
struct RenderTree
{
    // Tree<RenderBox> tree;
};



template <typename T>
struct UIArray
{
    Arr<TreeNode<T>> array;
};


template <typename T>
struct Node
{
    
};


struct Root
{

};


};