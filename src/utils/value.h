#ifndef VALUE_H
#define VALUE_H

class Value {
    int maxValue_;
	int currentValue_;

    public:
		Value(int maxValue, int currentValue);
        int GetCurrent() const;
        int GetMax() const;
        bool IsEmpty() const;
		bool IsFull() const;
        void Increase(int amount);
		void Decrease(int amount);
		void SetMax(int newMaxValue);
};

#endif