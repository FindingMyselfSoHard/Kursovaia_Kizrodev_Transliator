#ifndef BLACKBOX_H
#define BLACKBOX_H
#include <list>

class BlackBox
{
private:
    int size_of_arr;
    float* array_black_box;
    float find_var;
    int col_of_elem;
    std::list<float> elements_black_box;
    std::list<int> index_black_box;
public:
    BlackBox();
    BlackBox(int size_of_arr_get, float find_varriable, float* get_array)
    {
        size_of_arr = size_of_arr_get;
        find_var = find_varriable;
        array_black_box = get_array;
        col_of_elem=0;
        findingResults();
    }
    ~BlackBox()
    {
        delete[] array_black_box;
        elements_black_box.clear();
        index_black_box.clear();
    }
    std::list<float> getVectorElements()
    {
        return elements_black_box;
    }
    std::list<int> getVectorIndex()
    {
        return index_black_box;
    }
    int getColOfElem()
    {
        return col_of_elem;
    }

private:
    void findingResults()
    {
        for (int i = 0; i < size_of_arr; i++)
            if (array_black_box[i] > find_var)
            {
                col_of_elem++;
                elements_black_box.push_back(array_black_box[i]);
                index_black_box.push_back(i);
            }
    }
};

#endif // BLACKBOX_H
