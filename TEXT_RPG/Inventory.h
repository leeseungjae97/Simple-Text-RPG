#pragma once
#include "pch.h"

template <typename T>
class Inventory
{
public:
	Inventory();
	Inventory(Inventory& inventory);
	Inventory& operator=(const Inventory& inventory);
	//T operator[]()
	~Inventory();

	void AddItem(T item);
	void RemoveLastItem();
	void PrintAllItems();
	void Resize(int capacity);
	int GetSize() { return size_; }
	int GetCapacity() { return capacity_; }
	bool empty() { return size_ == 0; }
	bool compareByPrice(const T& a, const T& b);
	void SortItems();
	int FindItmeCount(string name);
	bool UseItem(string name, int count);

private:
	T* pItems_;
	int capacity_;
	int size_;
};

template<typename T>
inline Inventory<T>::Inventory()
	: capacity_(10),
	size_(0)
{

	pItems_ = new T[capacity_];
}

template<typename T>
Inventory<T>::Inventory(Inventory& inventory)
{
	if (size_ > 0)
	{
		delete[] pItems_;
	}

	pItems_ = new T[inventory.GetCapacity()];
	for (int i = 0; i < inventory.GetSize(); ++i)
	{
		pItems_[i] = inventory.pItems_[i];
	}
}

template <typename T>
Inventory<T>& Inventory<T>::operator=(const Inventory& inventory)
{
	if (this == &inventory)
		return *this;

	T* newItems = new T[inventory.capacity_];
	for (int i = 0; i < inventory.size_; ++i)
	{
		newItems[i] = inventory.pItems_[i];
	}

	delete[] pItems_;
	pItems_ = newItems;
	capacity_ = inventory.capacity_;
	size_ = inventory.size_;

	return *this;
}

template<typename T>
inline Inventory<T>::~Inventory()
{
	delete[] pItems_;
}

template<typename T>
void Inventory<T>::AddItem(T item)
{
	if (size_ + 1 > capacity_)
	{
		Resize(capacity_ * 2);
	}

	pItems_[size_] = item;
	size_++;
}

template<typename T>
void Inventory<T>::RemoveLastItem()
{
	if (size_ == 0)
		return;
	pItems_[size_ - 1] = T{};
	size_--;
}

template<typename T>
void Inventory<T>::PrintAllItems()
{
	for (int i = 0; i < size_; ++i)
	{
		cout << i + 1 << ". " << pItems_[i].name << ' ' << pItems_[i].price << '\n';
	}
	cout << '\n';
}

template<typename T>
void Inventory<T>::Resize(const int capacity)
{
	if (capacity <= 0 || capacity_ == capacity)
		return;

	T* tmp = new T[capacity];

	int copyCount = (size_ < capacity) ? size_ : capacity;
	if (copyCount != 0)
	{
		for (int i = 0; i < copyCount; ++i)
		{
			tmp[i] = pItems_[i];
		}
	}
	
	delete[] pItems_;
	pItems_ = tmp;
	capacity_ = capacity;
	size_ = copyCount;
}

template<typename T>
bool Inventory<T>::compareByPrice(const T& a, const T& b)
{
	return a.price < b.price;
}

template<typename T>
void Inventory<T>::SortItems()
{
	sort(pItems_, pItems_ + size_, [](const T& a, const T& b)
	{
		return a.price < b.price;
	});
}

template<typename T>
inline int Inventory<T>::FindItmeCount(string name)
{
	int cnt = 0;
	for (int i = 0; i < size_; ++i)
	{
		if (pItems_[i].name == name)
			cnt++;
	}
	return cnt;
}

template<typename T>
inline bool Inventory<T>::UseItem(string name, int count)
{
	int cnt = FindItmeCount(name);
	if (cnt < count)
	{
		cout << "Short on Ingredient.\n";
		return false;
	}
	for (int i = 0; i < size_; ++i)
	{
		if (pItems_[i].name == name)
		{
			Item tmp = pItems_[size_ - 1];
			pItems_[size_ - 1] = pItems_[i];
			RemoveLastItem();
		}
	}

	return true;
}
