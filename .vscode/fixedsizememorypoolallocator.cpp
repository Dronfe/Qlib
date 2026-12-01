template  <typename block, size_t Block_Count>

union Node { 
    block data; 
    Node* node;

}; 

MemoryPool(){ 
    pool = static_cast<Node*>(::operator new(sizeof(Node) * Block_Count)); 
    Head = pool; 
    
    for(size_i = 0;i < Block_Count - 1; i++){ 
        pool[i].next = &pool[i+1];
    }


    pool[Book_Count - 1].next = nullptr; 
}


void* allocate(){ 

    if(!Head) return nullptr; 
    Node* node = Head; 
    Head = Head->next; 

    return &(nod->data);
}
void deallocate(void* ptr){
    if (!ptr) return; 
    Node* node = static_cast<Node*>(ptr);
    node->next = Head;
    Head = node;
}