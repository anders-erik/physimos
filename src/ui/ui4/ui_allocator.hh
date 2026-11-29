#pragma once

#include "ui_node.hh"

#define MAX_UI_NODES 100


/* Alloactes base-UINodes contigously */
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
