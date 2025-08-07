#pragma once

#include "CoreMinimal.h"

template<typename T>
class TLimitedQueue
{
public:
	explicit TLimitedQueue(const int32 InMaxLength)
	: MaxLength(InMaxLength)
	{
		check(MaxLength > 0);
	}

	void Enqueue(const T& Item)
	{
		if (Queue.Num() >= MaxLength)
		{
			Queue.RemoveAt(0); // Drop oldest
		}
		Queue.Add(Item);
	}

	bool Dequeue(T& OutItem)
	{
		if (Queue.Num() == 0)
		{
			return false;
		}
		OutItem = Queue[0];
		Queue.RemoveAt(0);
		return true;
	}

	bool Peek(T& OutItem) const
	{
		if (Queue.Num() == 0)
		{
			return false;
		}
		OutItem = Queue[0];
		return true;
	}

	void Empty()
	{
		Queue.Empty();
	}

	int32 Num() const
	{
		return Queue.Num();
	}

	bool IsEmpty() const
	{
		return Queue.Num() == 0;
	}

	bool Contains(T) const
	{
		return Queue.Contains(T());
	}

private:
	TArray<T> Queue;
	int32 MaxLength;
};