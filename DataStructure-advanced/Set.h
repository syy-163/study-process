#pragma once

#include "RBTree.h"

namespace bit 
{
    template<class K>
    class set
    {
        struct SetKeyOfT
        {
            const K& operator()(const K& k)
            {
                return k;
            }
        };
    public:
        typedef typename RBTree<K, const K, SetKeyOfT>::iterator iterator;
        typedef typename RBTree<K, const K, SetKeyOfT>::const_iterator const_iterator;

        iterator begin() {
			return _t.begin();
		}

		iterator end() {
			return _t.end();
		}

		const_iterator begin() const {
			return _t.begin();
		}

		const_iterator end() const {
			return _t.end();
		}

		pair<iterator, bool> insert(const K& k) {
			return _t.Insert(k);
		}

		iterator find(const K& k) {
			return _t.Find(k);
		}

    private:
        RBTree<K, const K, SetKeyOfT> _t;
    };
}