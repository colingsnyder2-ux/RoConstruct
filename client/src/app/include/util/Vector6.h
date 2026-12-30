// Vector6.h
// Declares Vector6.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once

template <typename T>
class Vector6
{
private:
	T data[6];
public:
	Vector6(const T& value)
	{
		for (int i = 5; i >= 0; i--)
			data[i] = value;
	}

	Vector6() {}

	T& operator[](int i) { return data[i]; }
	const T& operator[](int i) const { return data[i]; }
};
