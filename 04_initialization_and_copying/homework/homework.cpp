/*                            Домашнее задание                            
Госопдин Владимиров решил совсем уж оторваться на своих студентах и заставил их написать с НУЛЯ контейнер с поисковым САМОБАЛАНСИРУЮЩИМСЯ сука деревом

Не знаю как у студентов МФТИ, но у меня например не было курса алогиртмов и структур данных, я полный самоучка в этой теме.

Ну, как нибудь прорвёмся.

Итак ТЗ
1. Контейнер в котором релизовано дерево поиска
2. Дерево должно самобалансироваться и все операции над ним должны выполняться за log(n)
3.Реализовать конечно деструктор, копирующий конструктор и оператор присваивания
4.Сама программа принимает на вход ключи и команды 'm' и 'n' 
где 'm j' зпрос на поиск j-го наименьшего элемента во всём дереве
где 'n j' запрос на поиск количества элементов меньших чем j


писать буду Красно-черное дерево видимо, потомучто никогда раньше его не касался
*/
#include <iostream>


namespace my{
    enum Color {RED, BLACK};
    
    template <typename T>
    class RBTree{
        private:
            class TreeNode{
            public:
                T key_;
                TreeNode* left_ = nullptr;
                TreeNode* right_ = nullptr;
                TreeNode* parent_ = nullptr;
                Color color_;
                size_t subtree_size_ = 1;

                TreeNode(T key) : key_(key), color_(BLACK) {std::cout << "Node created: " << key_ <<  std::endl;}
                TreeNode(T key, Color color) : TreeNode(key) {color_ = color;}
                TreeNode(T key, Color color, TreeNode* parent): TreeNode(key, color) {parent_ = parent;}  
                

                TreeNode* grandfather(){
                    if(parent_ != nullptr){
                        if(parent_->parent_ != nullptr){
                            return parent_->parent_;
                        }
                    }
                    else{
                        return nullptr;
                    }
                }
                /*--------------------------------------------------------------------*/
                TreeNode* uncle(){
                    if(grandfather() != nullptr){
                        if(parent_ == grandfather()->left_) return grandfather()->right_;
                        if(parent_ == grandfather()->right_) return grandfather()->left_;
                    }
                    else{
                        return nullptr;
                    }
                    return nullptr;
                }
            };
            
            int size_;
            /*------------------------------------------------------------------------*/
            void insert(T key, TreeNode* subtree_root){
                    if(key <= subtree_root->key_){
                        if(subtree_root->left_ == nullptr){
                            TreeNode* newbie_ptr = new TreeNode{key, RED, subtree_root};
                            subtree_root->left_ = newbie_ptr;
                            insert_fixup(newbie_ptr);
                            update_size_upward(newbie_ptr);
                            size_++;                       
                        }
                        else{
                            insert(key, subtree_root->left_);
                        }
                    }
                    else{
                        if(subtree_root->right_ == nullptr){
                                TreeNode* newbie_ptr = new TreeNode{key, RED, subtree_root};
                                subtree_root->right_ = newbie_ptr;
                                insert_fixup(newbie_ptr);
                                update_size_upward(newbie_ptr);
                                size_++;                       
                            }
                        else{
                            insert(key, subtree_root->right_);
                        } 
                    }
                }
            /*------------------------------------------------------------------------*/
            void insert_fixup(TreeNode* node) {
                while (node != root_ && node->parent_->color_ == RED) {
                    TreeNode* parent = node->parent_;
                    TreeNode* grandparent = parent->parent_;
                    TreeNode* uncle = (parent == grandparent->left_) ? grandparent->right_ : grandparent->left_;
                                        
                    if (uncle != nullptr && uncle->color_ == RED) {
                        // случай 1: перекраска + подъём
                        parent->color_ = BLACK;
                        uncle->color_ = BLACK;
                        grandparent->color_ = RED;
                        node = grandparent;
                    } else {
                        if (parent == grandparent->left_) {
                            if (node == parent->right_) {
                                // случай 2 (LR)
                                node = parent;
                                rotate_left(node);
                                parent = node->parent_;
                            }
                            // случай 3 (LL)
                            parent->color_ = BLACK;
                            grandparent->color_ = RED;
                            rotate_right(grandparent);
                        } else {
                            if (node == parent->left_) {
                                // случай 2 (RL)
                                node = parent;
                                rotate_right(node);
                                parent = node->parent_;
                            }
                            // случай 3 (RR)
                            parent->color_ = BLACK;
                            grandparent->color_ = RED;
                            rotate_left(grandparent);
                        }
                    }
                }
                root_->color_ = BLACK;
            }
            /*------------------------------------------------------------------------*/
            void rotate_left(TreeNode* node){
                TreeNode* pivot = node->right_;
                pivot->parent_ = node->parent_; /* при этом, возможно, pivot становится корнем дерева */
                if (node->parent_ != nullptr) {
                    if (node->parent_->left_==node)
                        node->parent_->left_ = pivot;
                    else
                        node->parent_->right_ = pivot;
                }
                else{
                    root_ = pivot;
                }		
                
                node->right_ = pivot->left_;
                if (pivot->left_ != nullptr)
                    pivot->left_->parent_ = node;

                node->parent_ = pivot;
                pivot->left_ = node;
                update_size(node);
                update_size(pivot);
            }
            /*-------------------------------------------------------------------------*/
            void rotate_right(TreeNode* node){
                TreeNode* pivot = node->left_;
	
                pivot->parent_ = node->parent_; /* при этом, возможно, pivot становится корнем дерева */
                if (node->parent_ != nullptr) {
                    if (node->parent_->left_==node)
                        node->parent_->left_ = pivot;
                    else
                        node->parent_->right_ = pivot;
                }
                else{
                    root_ = pivot;
                }		
                
                node->left_ = pivot->right_;
                if (pivot->right_ != nullptr)
                    pivot->right_->parent_ = node;

                node->parent_ = pivot;
                pivot->right_ = node;
                update_size(node);
                update_size(pivot);
            }
            /*------------------------------------------------------------------------*/
            TreeNode* min(TreeNode* node){
                if(node->left_ != nullptr){
                    return min(node->left_);
                }
                else{
                    return node;
                }
            }
            /*------------------------------------------------------------------------*/
            TreeNode* max(TreeNode* node){
                if(node->right_ != nullptr){
                    return max(node->right_);
                }
                else{
                    return node;
                }
            }
            void update_size(TreeNode* node) {
                if (!node) return;
                node->subtree_size_ = 1  + (node->left_ ? node->left_->subtree_size_ : 0) + (node->right_ ? node->right_->subtree_size_ : 0);            
            }
            void update_size_upward(TreeNode* node){
                while (node != nullptr) {
                    node->subtree_size_ = 1
                        + (node->left_  ? node->left_->subtree_size_  : 0)
                        + (node->right_ ? node->right_->subtree_size_ : 0);
                    node = node->parent_;
                }           
            }
            TreeNode* search(T key) {
                TreeNode* node = root_;
                while (node != nullptr && node->key_ != key) {
                    if (key < node->key_) {
                        node = node->left_;
                    } else {
                        node = node->right_;
                    }
                }
                return node;   // nullptr, если не нашли
            }
        public:
            RBTree() : size_(0) {}

            RBTree(const RBTree& other) {
                root_ = clone(other.root_);
                size_ = other.size_;
            }

            ~RBTree() {destroy(root_);}

            RBTree& operator= (const RBTree& other){
                if(&other == this) return *this;
                
                destroy(root_);
                root_ = clone(other.root_);
                size_ = other.size_;

                return *this;


            }


            TreeNode* root_ = nullptr;

            TreeNode* clone(TreeNode* node){
                if(node == nullptr) return nullptr;
                TreeNode* new_node = new TreeNode(node->key_, node->color_);
                new_node->left_ = clone(node->left_);
                new_node->right_ = clone(node->right_);
                if(new_node->left_) new_node->left_->parent_ = new_node;
                if(new_node->right_) new_node->right_->parent_ = new_node;
                new_node->subtree_size_ = node->subtree_size_;

                return new_node;
            }
            /*-----------------------------------------------------------------------*/
            void destroy(TreeNode* node){
                if(node == nullptr) return;
                destroy(node->right_);
                destroy(node->left_);

                delete node;
            }
            /*------------------------------------------------------------------------*/
            int get_size(){

                return size_;
            }
            /*------------------------------------------------------------------------*/
            void insert(T key){
                if(root_ == nullptr){
                    root_ = new TreeNode{key};
                    size_++;
                }
                else if(key <= root_->key_){
                    if(root_->left_ == nullptr){
                        TreeNode* newbie_ptr = new TreeNode{key, RED, root_};
                        root_->left_ = newbie_ptr;
                        insert_fixup(newbie_ptr);
                        update_size_upward(newbie_ptr);
                        size_++;                        
                    }
                    else{
                        insert(key, root_->left_);
                    }
                }
                else{
                   if(root_->right_ == nullptr){
                        TreeNode* newbie_ptr = new TreeNode{key, RED, root_};
                        root_->right_ = newbie_ptr; 
                        insert_fixup(newbie_ptr);
                        update_size_upward(newbie_ptr);
                        size_++;                       
                    }
                    else{
                        insert(key, root_->right_);
                    } 
                }
            }
            /*------------------------------------------------------------------------*/
            TreeNode* min(){
                if(root_->left_ != nullptr){
                    return min(root_->left_);
                }
                else{
                    return root_;
                }
            }
            /*------------------------------------------------------------------------*/
            TreeNode* max(){
                if(root_->right_ != nullptr){
                    return max(root_->right_);
                }
                else{
                    return root_;
                }
            }
            /*------------------------------------------------------------------------*/
            T m(int j){
                TreeNode* node = root_;
                while(node->subtree_size_ >= j && node != nullptr){
                    size_t left_size = (node->left_ != nullptr) ? node->left_->subtree_size_ : 0;
                    if(left_size + 1 == j) return node->key_;
                    else if(j <= left_size) node = node->left_;
                    else{
                        j -= left_size + 1;
                        node = node->right_;
                    }
                }
                std::cout << "Нет столько элементов в дереве" << std::endl;
                return -1;
            }
            /*------------------------------------------------------------------------s*/
            size_t n(T j) {
                size_t count = 0;
                TreeNode* cur = root_;
                while (cur) {
                    if (j <= cur->key_) {
                        cur = cur->left_;
                    } else {
                        count += (cur->left_ ? cur->left_->subtree_size_ : 0) + 1;
                        cur = cur->right_;
                    }
                }
                return count;
            }
    };

};


int main() {
    my::RBTree<int> tree;
    
    tree.insert(1);
    tree.insert(2);
    tree.insert(3);
    tree.insert(4);
    tree.insert(5);
    tree.insert(6);
    tree.insert(7);
    tree.insert(8);
    tree.insert(9);
    tree.insert(10);

    size_t left_size = tree.root_->left_->subtree_size_;
    size_t right_size = tree.root_->right_->subtree_size_;

    std::cout << left_size << " " << right_size << std::endl;

    int minimum = tree.m(3);
    size_t amount = tree.n(5);
    std::cout << minimum << " " << amount << std::endl;
    return 0;
}
