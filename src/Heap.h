#pragma once

template <typename T>
class Compare
{
public:
	bool operator()(T a, T b)
	{
		return a < b;
	}
};

template <typename T, typename C = Compare<T>>
class Heap
{
public:
	Heap(int size)
	{
		_buffer = new T*[size + 1];
		_capacity = size;
	}

	~Heap()
	{
		delete _buffer;
		_buffer = nullptr;
	}

	int size()
	{
		return _size;
	}

	bool empty()
	{
		return _size == 0;
	}

	void clear()
	{
		_size = 0;
	}

	void swap(int x, int y)
	{
		T* tmp = _buffer[x];
		_buffer[x] = _buffer[y];
		_buffer[y] = tmp;
		_buffer[x]->index = x;
		_buffer[y]->index = y;
	}

	bool push(T* data)
	{
		if (_size >= _capacity)
			return false;

		_size++;
		_buffer[_size] = data;
		data->index = _size;
		int curr = _size;
		while (curr > 1)
		{
			int parent = curr / 2;

			if (!_lessThan(_buffer[parent], _buffer[curr]))
			{
				swap(parent, curr);
			}

			curr = parent;
		}

		return true;
	}

	bool pop(T** data)
	{
		if (_size <= 0)
			return false;

		*data = _buffer[1];
		_buffer[1] = _buffer[_size];
		_size--;
		int curr = 1;

		while (curr < _size)
		{
			int left = curr * 2;
			int right = curr * 2 + 1;
			int next;
			
			if (left > _size)
			{
				break;
			}
			else if (left == _size)
			{
				next = left;
			}
			else
			{
				if (_lessThan(_buffer[left], _buffer[right]))
				{
					next = left;
				}
				else
				{
					next = right;
				}
			}

			if (_lessThan(_buffer[curr], _buffer[next]))
			{
				break;
			}
			swap(curr, next);
			curr = next;
		}

		return true;
	}

	T** GetBufferPtr()
	{
		return _buffer + 1;
	}

	void increaseKey(T* data)
	{
		int curr = data->index;
		while (curr > 1)
		{
			int parent = curr / 2;

			if (!_lessThan(_buffer[parent], _buffer[curr]))
			{
				swap(parent, curr);
			}

			curr = parent;
		}
	}

private:
	int _size = 0;
	int _capacity;
	T** _buffer;
	C _lessThan;
};
