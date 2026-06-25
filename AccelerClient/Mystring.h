#ifndef MY_STRING_H
#define MY_STRING_H
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>

template<typename T>
class vm_allocator :public std::allocator<T> {
public:
	typedef size_t size_type;
	typedef T* pointer;
	typedef const T* const_pointer;

	template<typename _Tp1>
	struct rebind
	{
		typedef vm_allocator<_Tp1> other;
	};
	pointer allocate(size_type n, const void *hint = 0) {
		UNREFERENCED_PARAMETER(hint);
		void* pBuffer = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, n * sizeof(T));
		return (pointer)pBuffer;
	}

	void deallocate(pointer p, size_type n) {
		UNREFERENCED_PARAMETER(n);
		if (p)
			HeapFree(GetProcessHeap(), 0, p);
	}

	vm_allocator() throw() :std::allocator<T>() {}
	vm_allocator(const vm_allocator &a) throw() :std::allocator<T>(a) {}

	template<class U>
	vm_allocator(const vm_allocator<U> &a) throw() :std::allocator<T>(a) {}

	~vm_allocator() throw() {}
};
typedef std::basic_string<char, std::char_traits<char>, vm_allocator<char>> Mystring;

#endif
