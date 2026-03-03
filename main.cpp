#include <iostream>

template< class T >
struct BiList {
  T val;
  BiList< T > * next;
  BiList< T > * prev;
};

template< class T >
BiList< T >* fake(BiList< T >* h)
{
  BiList< T >* r = static_cast< BiList< T >* >(::operator new (sizeof(BiList< T >*)));
  if (!h) {
    r->next = r;
    r->prev = r;
    return r;                        // должен быть конструтор по умолчанию,                  
  }                                  // т.к. мы нигде не присваиваем значение r->val,         
  r->next = h;                       // значит оператора копирующего присваивания нет,        
  r->prev = h->prev;                 // а присвоить значение надо -> конструтор по умолчанию. 
  h->prev->next = r;
  h->prev = r;
  return r;
}

template< class T >
BiList< T >* rmfake(BiList< T >* h) noexcept
{
  BiList< T >* ret = h->next;
  ret->prev = h->prev;
  h->prev->next = ret;
  ::operator delete(h);
  return ret;
}

template< class T >
BiList< T >* add(BiList< T >* h, const T& d)
{
  BiList< T >* n = new BiList< T >{ d, h, h->prev }; // КОПИРУЮЩИЙ КОНСТРУКТОР!
  h->prev = n;
  return n;
}

template< class T >
BiList< T >* insert(BiList< T >* h, const T& d)
{
  return h->next = add(h->next, d);
}

template< class T >
BiList< T >* cut(BiList< T >* h) noexcept
{
  BiList< T >* prev = h->prev;
  BiList< T >* next = h->next;
  delete h;                                         // ДЕСТРУКТОР
  next->prev = prev;
  prev->next = next;
  return next;
}

template< class T >
BiList< T >* erase(BiList< T >* h) noexcept
{
  return h->next = cut(h->next);
}

template< class T >
BiList< T >* clear(BiList< T >* h, BiList< T >* e) noexcept
{
  while (h != e) {
    h = cut(h);
  }
  return h;
}

template< class T >
void destroy(BiList< T >* h) noexcept
{
  while (h->next != h) {
    h = erase(h);
  }
  delete h;
}

template< class T, class F >
F traverseForward(F f, BiList< T >* h, BiList< T >* e)
{
  for (; h != e; h = h->next) {
    f(h->val);                             // Перегрузка ()
  }
  return f; // Копирующий конструтор
}

template< class T, class F >
F traverseBackward(F f, BiList< T >* h, BiList< T >* e)
{
  for (; h != e; h = h->prev) {
    f(h->val);
  }
  return f;
}

template< class T, class F >
F traverseAllForward(F f, BiList< T >* h)
{
  BiList< T >* fa = fake(h);
  BiList< T >* t = fa->next;
  for (; t != fa; t = t->next) {
    f(t->val);
  }
  rmfake(fa);
  return f;
}

template< class T, class F >
F traverseAllBackward(F f, BiList< T >* h)
{
  BiList< T >* fa = fake(h);
  BiList< T >* t = fa->prev;
  for (; t != fa; t = t->prev) {
    f(t->val);
  }
  rmfake(fa);
  return f;
}

template< class T >
BiList< T >* convert(T* arr, size_t size)
{
  BiList< T >* f = fake< T >(nullptr);
  BiList< T >* t = f;
  for (size_t i = 0; i < size; i++) {
    try {
      t = insert(t, arr[i]);
    } catch (...) {
      destroy(f->next);
      throw;
    }
  }
  return rmfake(f);
}

template< class T >
void printValue(const T& val)
{
    std::cout << val << " ";
}

int main()
{
  size_t size = 6;
  int* arr = new int[size]{1, 2, 3, -5, -6, -7};
  BiList< int >* head = convert(arr, size);
  traverseAllBackward(printValue< int >, head);
  std::cout << "\n";
  traverseAllForward(printValue< int >, head);
  std::cout << "\n";
  destroy(head);
}
