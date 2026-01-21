#ifndef WHITEBOX_H
#define WHITEBOX_H


#include <list>
#include <QDebug>

class WhiteBox
{
private:
    size_t size_of_arr;
    std::list<float> white_box_vec_el;
    float sum_of_neg_el;
    float* array_white_box;
    size_t last_positive_num;
    bool chek_the_find_size;

public:
    WhiteBox();
    WhiteBox(size_t size_of_arr_get, float* get_array)
    {
        chek_the_find_size = false;
        size_of_arr = size_of_arr_get;
        sum_of_neg_el = 0;
        last_positive_num = 0;
        array_white_box = get_array;
        findingResults();
    }
    ~WhiteBox()
    {
        delete[] array_white_box;
        white_box_vec_el.clear();
    }
    float* getArrayBlackbox()
    {
        return(array_white_box);
    }
    std::list<float> getVectorElements()
    {
        return white_box_vec_el;
    }
    float getSum()
    {
        return sum_of_neg_el;
    }
    void setNewParam(size_t size_of_arr_get, float* get_array)
    {
        chek_the_find_size = false;
        size_of_arr = size_of_arr_get;
        sum_of_neg_el = 0;
        last_positive_num = 0;
        array_white_box = get_array;
        findingResults();
    }
    bool getChekFindSizeRes()
    {
        return chek_the_find_size;
    }

private:
    void findingResults()
    {
        for(int i=0;i<(int)size_of_arr;i++)
            if(array_white_box[i] >= 0)
                last_positive_num = i+1;

        if(last_positive_num > size_of_arr)
        {
            qDebug() << "Программа вышла за пределы массива, результат наших поисков: " + QString::number(last_positive_num);
            qDebug() << " Размер нашего массива: " + QString::number(size_of_arr) + " Результат будет обнулен!";
            last_positive_num = 0;
            chek_the_find_size = true;
        }

        for (int i = 0; i < (int)last_positive_num; i++)
        {
            sum_of_neg_el += array_white_box[i];
            white_box_vec_el.push_back(array_white_box[i]);
        }
    }
};

#endif // WHITEBOX_H
