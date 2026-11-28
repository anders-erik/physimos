#pragma once


#include "lib/bitmap.hh"
#include "lib/llist.hh"
#include "lib/arr.hh"

#include "math/vecmat.hh"

#include "io/hid/input.hh"

#include "ui_node.hh"
#include "ui_event.hh"
#include "ui_font_bitmap.hh"


#define MAX_UI_NODES 100
#define FONT_SIZE_PX 30


struct UIAllocator
{
    UINode nodes[MAX_UI_NODES];
    bool occupied_slots[MAX_UI_NODES] {0};

    unsigned long max_node_count = MAX_UI_NODES;
    unsigned long node_count = 0;

    UIAllocator() {}

    UINode* new_node()
    {
        for(uint i = 0; i < MAX_UI_NODES; i++)
        {

            if(!occupied_slots[i])
            {
                occupied_slots[i] = true;
                node_count++;
                return (nodes + i);
            }
        }

        Print::ln("ERROR: requested new UINode from allocator but there were no available space. ");

        return nullptr;
    }

    /** Logically clears a slot in the memory, and calls the UINode destructor to clear any held resources. */
    void delete_node(UINode* _node)
    {
        bool node_deletion_confirmed = false;

        for(uint i = 0; i < MAX_UI_NODES; i++)
        {
            if(occupied_slots[i])
            {
                if(_node == (nodes + i))
                {
                    occupied_slots[i] = false;
                    node_count--;
                    _node->~UINode();
                    node_deletion_confirmed = true;
                    break;
                }
            }
        }

        if(!node_deletion_confirmed)
            Print::ln("ERROR: requested UINode deletion from allocator failed. Unable to find a matching UINode in memory.");

        return;
    }

};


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

