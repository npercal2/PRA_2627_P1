#ifndef LISTARRAY_H
#define LISTARRAY_H

#include <ostream>
#include <stdexcept>
#include "List.h"

template <typename T>
class ListArray : public List<T> {
	private:
		T* arr;
		int max;
		int n;
		static const int MINSIZE = 2;
		
		void resize(int new_size){
			T* new_arr = new T[new_size];
			for(int i = 0; i < n; i++){
				new_arr[i] = arr[i];
			}
			delete[] arr;
			arr = new_arr;
			max = new_size;
		}

	public:
		ListArray(){
			max = MINSIZE;
			arr = new T[max];
			n = 0;
		}

		~ListArray() override{
			delete[] arr;
		}

		T operator[](int pos){
			if(pos < 0 || pos >= n){
				throw std::out_of_range("Posición fuera del rango establecido.");
			}		
			return arr[pos];
		}

		friend std::ostream& operator<<(std::ostream &out, ListArray<T> &list){
			out << "List => [";
			if (list.n > 0){
				out << std::endl;
				for(int i = 0; i < list.n; i++){
					out << " " << list.arr[i] << std::endl;
				}
			}
			out << "]";
			return out;
		}

		void insert(int pos, T e) override{
			if(pos < 0 || pos > n){
				throw std::out_of_range("Posición fuera del rango establecido.");
			}
			if(n >= max){
				resize(max*2);
			}

			for(int i = n; i > pos ; i--){
				arr[i] = arr[i-1];
			}

			arr[pos] = e;
			n++;
		}

		void append(T e) override{
			insert(n, e);
		}

		void prepend(T e) override{
			insert(0, e);
		}

		T remove(int pos) override{
			if(pos < 0 || pos >= n){
				throw std::out_of_range("Posición fuera del rango establecido.");
			}

			T e = arr[pos];

			for(int i = pos; i < n - 1; i++){
				arr[i] = arr[i + 1];
			}

			n--;
			return e;
		}

		T get(int pos) override{
			if(pos < 0 || pos >= n){
				throw std::out_of_range("Posición fuera del rango establecido.");
			}
			return arr[pos];
		}

		int search(T e) override{
			for(int i = 0; i < n; i++){
				if(arr[i] == e){
					return i;
				}
			}
			return -1;		
		}

		bool empty() override{
			return n == 0;
		}

		int size() override{
			return n;
		}

};

#endif
