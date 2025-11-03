/**
 * implement a container like std::linked_hashmap
 */
#ifndef SJTU_LINKEDHASHMAP_HPP
#define SJTU_LINKEDHASHMAP_HPP

// only for std::equal_to<T> and std::hash<T>
#include <functional>
#include <cstddef>
#include "utility.hpp"
#include "exceptions.hpp"

namespace sjtu {
    /**
     * In linked_hashmap, iteration ordering is differ from map,
     * which is the order in which keys were inserted into the map.
     * You should maintain a doubly-linked list running through all
     * of its entries to keep the correct iteration order.
     *
     * Note that insertion order is not affected if a key is re-inserted
     * into the map.
     */
    
template<
	class Key,
	class T,
	class Hash = std::hash<Key>, 
	class Equal = std::equal_to<Key>
> class linked_hashmap {
public:
	/**
	 * the internal type of data.
	 * it should have a default constructor, a copy constructor.
	 * You can use sjtu::linked_hashmap as value_type by typedef.
	 */
	typedef pair<const Key, T> value_type;
 
	/**
	 * see BidirectionalIterator at CppReference for help.
	 *
	 * if there is anything wrong throw invalid_iterator.
	 *     like it = linked_hashmap.begin(); --it;
	 *       or it = linked_hashmap.end(); ++end();
	 */
    class const_iterator;
private:
    struct Node; // forward declaration for iterators
public:
	class iterator {
	private:
		// owning container and current node pointer
		friend class linked_hashmap;
		friend class const_iterator;
        const linked_hashmap *owner;
        Node *current;
	public:
		// The following code is written for the C++ type_traits library.
		// Type traits is a C++ feature for describing certain properties of a type.
		// For instance, for an iterator, iterator::value_type is the type that the 
		// iterator points to. 
		// STL algorithms and containers may use these type_traits (e.g. the following 
		// typedef) to work properly. 
		// See these websites for more information:
		// https://en.cppreference.com/w/cpp/header/type_traits
		// About value_type: https://blog.csdn.net/u014299153/article/details/72419713
		// About iterator_category: https://en.cppreference.com/w/cpp/iterator
		using difference_type = std::ptrdiff_t;
		using value_type = typename linked_hashmap::value_type;
		using pointer = value_type*;
		using reference = value_type&;
		using iterator_category = std::bidirectional_iterator_tag;


		iterator() : owner(nullptr), current(nullptr) {}
		iterator(const iterator &other) : owner(other.owner), current(other.current) {}
		/**
		 * TODO iter++
		 */
		iterator operator++(int) {
			if (owner == nullptr || current == nullptr) throw invalid_iterator();
			iterator tmp(*this);
			current = current->next;
			return tmp;
		}
		/**
		 * TODO ++iter
		 */
		iterator & operator++() {
			if (owner == nullptr || current == nullptr) throw invalid_iterator();
			current = current->next;
			return *this;
		}
		/**
		 * TODO iter--
		 */
		iterator operator--(int) {
			if (owner == nullptr) throw invalid_iterator();
			if (current == nullptr) {
				// end()-- should move to tail if not empty
				if (owner->tail == nullptr) throw invalid_iterator();
				iterator tmp(*this);
				current = owner->tail;
				return tmp;
			}
			if (current->prev == nullptr) throw invalid_iterator();
			iterator tmp(*this);
			current = current->prev;
			return tmp;
		}
		/**
		 * TODO --iter
		 */
		iterator & operator--() {
			if (owner == nullptr) throw invalid_iterator();
			if (current == nullptr) {
				if (owner->tail == nullptr) throw invalid_iterator();
				current = owner->tail;
				return *this;
			}
			if (current->prev == nullptr) throw invalid_iterator();
			current = current->prev;
			return *this;
		}
		/**
		 * a operator to check whether two iterators are same (pointing to the same memory).
		 */
		value_type & operator*() const { return current->data; }
		bool operator==(const iterator &rhs) const { return owner == rhs.owner && current == rhs.current; }
        bool operator==(const const_iterator &rhs) const;
		/**
		 * some other operator for iterator.
		 */
		bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const const_iterator &rhs) const;

		/**
		 * for the support of it->first. 
		 * See <http://kelvinh.github.io/blog/2013/11/20/overloading-of-member-access-operator-dash-greater-than-symbol-in-cpp/> for help.
		 */
        value_type* operator->() const noexcept { return &current->data; }
	};
 
	class const_iterator {
		// it should has similar member method as iterator.
		//  and it should be able to construct from an iterator.
		private:
			friend class linked_hashmap;
			friend class iterator;
            typedef Node Node;
			const linked_hashmap *owner;
			const Node *current;
		public:
			using difference_type = std::ptrdiff_t;
			using value_type = typename linked_hashmap::value_type;
			using pointer = const value_type*;
			using reference = const value_type&;
			using iterator_category = std::bidirectional_iterator_tag;

			const_iterator() : owner(nullptr), current(nullptr) {}
			const_iterator(const const_iterator &other) : owner(other.owner), current(other.current) {}
			const_iterator(const iterator &other) : owner(other.owner), current(other.current) {}

			const_iterator operator++(int) {
				if (owner == nullptr || current == nullptr) throw invalid_iterator();
				const_iterator tmp(*this);
				current = current->next;
				return tmp;
			}
			const_iterator & operator++() {
				if (owner == nullptr || current == nullptr) throw invalid_iterator();
				current = current->next;
				return *this;
			}
			const_iterator operator--(int) {
				if (owner == nullptr) throw invalid_iterator();
				if (current == nullptr) {
					if (owner->tail == nullptr) throw invalid_iterator();
					const_iterator tmp(*this);
					current = owner->tail;
					return tmp;
				}
				if (current->prev == nullptr) throw invalid_iterator();
				const_iterator tmp(*this);
				current = current->prev;
				return tmp;
			}
			const_iterator & operator--() {
				if (owner == nullptr) throw invalid_iterator();
				if (current == nullptr) {
					if (owner->tail == nullptr) throw invalid_iterator();
					current = owner->tail;
					return *this;
				}
				if (current->prev == nullptr) throw invalid_iterator();
				current = current->prev;
				return *this;
			}
			reference operator*() const { return current->data; }
			pointer operator->() const noexcept { return &current->data; }
			bool operator==(const const_iterator &rhs) const { return owner == rhs.owner && current == rhs.current; }
			bool operator==(const iterator &rhs) const { return owner == rhs.owner && current == rhs.current; }
			bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
			bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
			// And other methods in iterator.
			// And other methods in iterator.
			// And other methods in iterator.
	};

    // cross-type comparisons defined after class template
 
	/**
	 * TODO two constructors
	 */
	linked_hashmap() : buckets(nullptr), bucket_count(0), element_count(0), head(nullptr), tail(nullptr), hasher(Hash()), equal(Equal()) {
		init_buckets(8);
	}
	linked_hashmap(const linked_hashmap &other) : buckets(nullptr), bucket_count(0), element_count(0), head(nullptr), tail(nullptr), hasher(other.hasher), equal(other.equal) {
		init_buckets(other.bucket_count ? other.bucket_count : 8);
		for (Node *p = other.head; p != nullptr; p = p->next) {
			insert(p->data);
		}
	}
 
	/**
	 * TODO assignment operator
	 */
	linked_hashmap & operator=(const linked_hashmap &other) {
		if (this == &other) return *this;
		clear();
		delete[] buckets;
		buckets = nullptr; bucket_count = 0;
		hasher = other.hasher; equal = other.equal;
		init_buckets(other.bucket_count ? other.bucket_count : 8);
		for (Node *p = other.head; p != nullptr; p = p->next) {
			insert(p->data);
		}
		return *this;
	}
 
	/**
	 * TODO Destructors
	 */
	~linked_hashmap() {
		clear();
		delete[] buckets;
	}
 
	/**
	 * TODO
	 * access specified element with bounds checking
	 * Returns a reference to the mapped value of the element with key equivalent to key.
	 * If no such element exists, an exception of type `index_out_of_bound'
	 */
	T & at(const Key &key) {
		Node *n = find_node(key);
		if (!n) throw index_out_of_bound();
		return n->data.second;
	}
	const T & at(const Key &key) const {
		Node *n = const_cast<linked_hashmap*>(this)->find_node(key);
		if (!n) throw index_out_of_bound();
		return n->data.second;
	}
 
	/**
	 * TODO
	 * access specified element 
	 * Returns a reference to the value that is mapped to a key equivalent to key,
	 *   performing an insertion if such key does not already exist.
	 */
	T & operator[](const Key &key) {
		Node *n = find_node(key);
		if (n) return n->data.second;
		value_type v(key, T());
		return insert(v).first->second;
	}
 
	/**
	 * behave like at() throw index_out_of_bound if such key does not exist.
	 */
	const T & operator[](const Key &key) const {
		Node *n = const_cast<linked_hashmap*>(this)->find_node(key);
		if (!n) throw index_out_of_bound();
		return n->data.second;
	}
 
	/**
	 * return a iterator to the beginning
	 */
	iterator begin() {
		iterator it; it.owner = this; it.current = head; return it;
	}
	const_iterator cbegin() const {
		const_iterator it; it.owner = this; it.current = head; return it;
	}
 
	/**
	 * return a iterator to the end
	 * in fact, it returns past-the-end.
	 */
	iterator end() {
		iterator it; it.owner = this; it.current = nullptr; return it;
	}
	const_iterator cend() const {
		const_iterator it; it.owner = this; it.current = nullptr; return it;
	}
 
	/**
	 * checks whether the container is empty
	 * return true if empty, otherwise false.
	 */
	bool empty() const { return element_count == 0; }
 
	/**
	 * returns the number of elements.
	 */
	size_t size() const { return element_count; }
 
	/**
	 * clears the contents
	 */
	void clear() {
		Node *p = head;
		while (p) {
			Node *nxt = p->next;
			delete p;
			p = nxt;
		}
		head = tail = nullptr;
		for (size_t i = 0; i < bucket_count; ++i) buckets[i] = nullptr;
		element_count = 0;
	}
 
	/**
	 * insert an element.
	 * return a pair, the first of the pair is
	 *   the iterator to the new element (or the element that prevented the insertion), 
	 *   the second one is true if insert successfully, or false.
	 */
	pair<iterator, bool> insert(const value_type &value) {
		Node *n = find_node(value.first);
		if (n) {
			iterator it; it.owner = this; it.current = n;
			return pair<iterator, bool>(it, false);
		}
		if ((element_count + 1) * 4 >= bucket_count * 3) rehash(bucket_count ? bucket_count * 2 : 8);
		n = new Node(value);
		// append to list
		n->prev = tail; n->next = nullptr;
		if (tail) tail->next = n; else head = n;
		tail = n;
		// insert to bucket (push front)
		size_t idx = bucket_index(value.first);
		n->hnext = buckets[idx];
		buckets[idx] = n;
		++element_count;
		iterator it; it.owner = this; it.current = n;
		return pair<iterator, bool>(it, true);
	}
 
	/**
	 * erase the element at pos.
	 *
	 * throw if pos pointed to a bad element (pos == this->end() || pos points an element out of this)
	 */
	void erase(iterator pos) {
		if (pos.owner != this || pos.current == nullptr) throw invalid_iterator();
		Node *n = pos.current;
		// unlink from list
		if (n->prev) n->prev->next = n->next; else head = n->next;
		if (n->next) n->next->prev = n->prev; else tail = n->prev;
		// unlink from bucket
		size_t idx = bucket_index(n->data.first);
		Node *&bucket_head = buckets[idx];
		if (bucket_head == n) bucket_head = n->hnext;
		else {
			Node *p = bucket_head;
			while (p && p->hnext != n) p = p->hnext;
			if (p) p->hnext = n->hnext;
		}
		delete n;
		--element_count;
	}
 
	/**
	 * Returns the number of elements with key 
	 *   that compares equivalent to the specified argument,
	 *   which is either 1 or 0 
	 *     since this container does not allow duplicates.
	 */
	size_t count(const Key &key) const {
		return const_cast<linked_hashmap*>(this)->find_node(key) ? 1 : 0;
	}
 
	/**
	 * Finds an element with key equivalent to key.
	 * key value of the element to search for.
	 * Iterator to an element with key equivalent to key.
	 *   If no such element is found, past-the-end (see end()) iterator is returned.
	 */
	iterator find(const Key &key) {
		Node *n = find_node(key);
		iterator it; it.owner = this; it.current = n; return it;
	}
	const_iterator find(const Key &key) const {
		Node *n = const_cast<linked_hashmap*>(this)->find_node(key);
		const_iterator it; it.owner = this; it.current = n; return it;
	}

private:
    struct Node {
		value_type data;
		Node *prev;
		Node *next;
		Node *hnext;
		Node(const value_type &v) : data(v), prev(nullptr), next(nullptr), hnext(nullptr) {}
	};

	Node **buckets;
	size_t bucket_count;
	size_t element_count;
	Node *head;
	Node *tail;
	Hash hasher;
	Equal equal;

	void init_buckets(size_t n) {
		bucket_count = n;
		buckets = new Node*[bucket_count];
		for (size_t i = 0; i < bucket_count; ++i) buckets[i] = nullptr;
	}

	size_t bucket_index(const Key &key) const {
		return hasher(key) % bucket_count;
	}

	Node* find_node(const Key &key) {
		if (bucket_count == 0) return nullptr;
		size_t idx = bucket_index(key);
		Node *p = buckets[idx];
		for (; p != nullptr; p = p->hnext) {
			if (equal(p->data.first, key)) return p;
		}
		return nullptr;
	}

	void rehash(size_t new_count) {
		Node **new_buckets = new Node*[new_count];
		for (size_t i = 0; i < new_count; ++i) new_buckets[i] = nullptr;
		for (Node *p = head; p != nullptr; p = p->next) {
			p->hnext = nullptr;
			size_t idx = hasher(p->data.first) % new_count;
			p->hnext = new_buckets[idx];
			new_buckets[idx] = p;
		}
		delete[] buckets;
		buckets = new_buckets;
		bucket_count = new_count;
	}
};

// Out-of-class definitions for cross-type iterator comparisons
template <class Key, class T, class Hash, class Equal>
inline bool linked_hashmap<Key, T, Hash, Equal>::iterator::operator==(const typename linked_hashmap<Key, T, Hash, Equal>::const_iterator &rhs) const {
    return owner == rhs.owner && current == rhs.current;
}

template <class Key, class T, class Hash, class Equal>
inline bool linked_hashmap<Key, T, Hash, Equal>::iterator::operator!=(const typename linked_hashmap<Key, T, Hash, Equal>::const_iterator &rhs) const {
    return !(*this == rhs);
}

}

#endif
