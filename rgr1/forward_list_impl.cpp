#include "forward_list_impl.h"

ForwardList::Iterator ForwardList::begin() {
    return Iterator(head_->next_);
}

ForwardList::Iterator ForwardList::end() {
    return Iterator(nullptr);
}

ForwardList::ConstIterator ForwardList::begin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::end() const {
    return ConstIterator(nullptr);
}

ForwardList::ConstIterator ForwardList::cbegin() const {
    return ConstIterator(head_->next_);
}

ForwardList::ConstIterator ForwardList::cend() const {
    return ConstIterator(nullptr);
}

ForwardList::Iterator ForwardList::before_begin() {
    return Iterator(head_);
}

ForwardList::ConstIterator ForwardList::before_begin() const {
    return ConstIterator(head_);
}

ForwardList::ConstIterator ForwardList::cbefore_begin() const {
    return ConstIterator(head_);
}

ForwardList::ForwardList() : size_(0) {
    head_ = new Node(0);
    head_->next_ = nullptr;
}

ForwardList::ForwardList(const ForwardList& other) : size_(0) {
    head_ = new Node(0);
    Node* tail = head_;
    for (Node* cur = other.head_->next_; cur != nullptr; cur = cur->next_) {
        Node* n = new Node(cur->value_);
        tail->next_ = n;
        tail = n;
        ++size_;
    }
}

ForwardList::ForwardList(size_t count, int32_t value) : size_(0) {
    head_ = new Node(0);
    for (size_t i = 0; i < count; ++i) {
        PushFront(value);
    }
}

ForwardList::ForwardList(std::initializer_list<int32_t> init) : size_(0) {
    head_ = new Node(0);
    Node* tail = head_;
    for (int32_t v : init) {
        Node* n = new Node(v);
        tail->next_ = n;
        tail = n;
        ++size_;
    }
}

ForwardList& ForwardList::operator=(const ForwardList& other) {
    if (this != &other) {
        Clear();
        Node* tail = head_;
        for (Node* cur = other.head_->next_; cur != nullptr; cur = cur->next_) {
            Node* n = new Node(cur->value_);
            tail->next_ = n;
            tail = n;
            ++size_;
        }
    }
    return *this;
}

ForwardList::~ForwardList() {
    Node* cur = head_;
    while (cur != nullptr) {
        Node* nxt = cur->next_;
        delete cur;
        cur = nxt;
    }
}

void ForwardList::PushFront(int32_t value) {
    Node* n = new Node(value);
    n->next_ = head_->next_;
    head_->next_ = n;
    ++size_;
}

void ForwardList::PopFront() {
    if (head_->next_ != nullptr) {
        Node* tmp = head_->next_;
        head_->next_ = tmp->next_;
        delete tmp;
        --size_;
    }
}

void ForwardList::Remove(int32_t value) {
    Node* prev = head_;
    Node* cur = head_->next_;
    while (cur != nullptr) {
        if (cur->value_ == value) {
            prev->next_ = cur->next_;
            Node* del = cur;
            cur = cur->next_;
            delete del;
            --size_;
        } else {
            prev = cur;
            cur = cur->next_;
        }
    }
}

void ForwardList::Clear() {
    Node* cur = head_->next_;
    while (cur != nullptr) {
        Node* nxt = cur->next_;
        delete cur;
        cur = nxt;
    }
    head_->next_ = nullptr;
    size_ = 0;
}

bool ForwardList::FindByValue(int32_t value) {
    for (Node* cur = head_->next_; cur != nullptr; cur = cur->next_) {
        if (cur->value_ == value) {
            return true;
        }
    }
    return false;
}

void ForwardList::Print(std::ostream& os) {
    bool first = true;
    for (Node* cur = head_->next_; cur != nullptr; cur = cur->next_) {
        if (!first) os << " ";
        os << cur->value_;
        first = false;
    }
}

int32_t ForwardList::Front() const {
    return head_->next_->value_;
}

size_t ForwardList::Size() const {
    return size_;
}
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other) {
    if (other.head_->next_ == nullptr) return;
    Node* p = pos.position_;
    Node* first = other.head_->next_;
    Node* last = first;
    while (last->next_ != nullptr) last = last->next_;
    last->next_ = p->next_;
    p->next_ = first;
    size_ += other.size_;
    other.head_->next_ = nullptr;
    other.size_ = 0;
}

void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other, ConstIterator it) {
    Node* p = pos.position_;
    Node* prev = it.position_;
    Node* target = prev->next_;
    if (target == nullptr) return;

    if (p == prev) return;
    if (p->next_ == prev) return;
    if (prev->next_ == p) return;

    prev->next_ = target->next_;
    target->next_ = p->next_;
    p->next_ = target;
    ++size_;
    --other.size_;
}
void ForwardList::SpliceAfter(ConstIterator pos, ForwardList& other,
                              ConstIterator first, ConstIterator last) {
    Node* p = pos.position_;
    Node* prev = first.position_;
    Node* first_node = prev->next_;
    Node* last_node = last.position_;
    if (first_node == nullptr || first_node == last_node) return;

    Node* range_end = first_node;
    size_t count = 0;
    while (range_end != nullptr && range_end != last_node) {
        ++count;
        if (range_end->next_ == last_node) break;
        range_end = range_end->next_;
    }

    prev->next_ = last_node;
    range_end->next_ = p->next_;
    p->next_ = first_node;
    size_ += count;
    other.size_ -= count;
}
