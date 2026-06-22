#include "PmergeMe.hpp"
#include <cstdlib>

PmergeMe::PmergeMe(void)
{
    std::cout << "Default constructor of PmergeMe" << std::endl;
}

PmergeMe::PmergeMe(const PmergeMe& copyPmergeMe)
{
    (void) copyPmergeMe;
    std::cout << "Copy constructor of PmergeMe" << std::endl;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& copyPmergeMe)
{
    (void) copyPmergeMe;
    return (*this);
}

void PmergeMe::checkArgs(const char **&argv)
{
    int i = 1;
    int j;

    while (argv[i] != NULL)
    {
        j = 0;
        while (argv[i][j] != '\0')
        {
            if (argv[i][j] == '+' && j == 0)
            {
                j ++;
                continue;
            }
            if (!isdigit(argv[i][j]))
            {
                throw std::runtime_error("Error: Argument invalid");
            }
            j ++;
        }
        if (j == 0 || (j == 1 && argv[i][0] == '+'))
        {
            throw std::runtime_error("Error: Empty argument");
        }
        i ++;
    }
}

void PmergeMe::sortVector(std::vector<int>& vec, const char **&argv)
{
    std::size_t i = 1;

    vec.clear();
    while (argv[i] != NULL)
    {
        vec.push_back(std::atoi(argv[i]));
        i ++;
    }

    std::cout << "Before: ";
    if (vec.size() > 50)
    {
        for (std::size_t x = 0; x < 4; x ++)
        {
            std::cout << vec[x] << " ";
        }
        std::cout << "[...]";
    }
    else
    {
        for (std::size_t x = 0; x < vec.size(); x ++)
        {
            std::cout << vec[x] << " ";
        }
    }
    std::cout << std::endl;


    //See every number unsorted
    /*for (std::size_t x = 0; x < vec.size(); x ++)
    {
        std::cout << vec[x] << " ";
    }
    std::cout << std::endl;*/


    vec = mergeVector(vec);

    

    
    std::cout << "After:  ";
    if (vec.size() > 5)
    {
        for (std::size_t x = 0; x < 4; x ++)
        {
            std::cout << vec[x] << " ";
        }
        std::cout << "[...]";
    }
    else
    {
        for (std::size_t x = 0; x < vec.size(); x ++)
        {
            std::cout << vec[x] << " ";
        }
    }
    std::cout << std::endl;

    //See every number sorted
    /*for (std::size_t x = 0; x < vec.size(); x ++)
    {
        std::cout << vec[x] << " ";
    }
    std::cout << std::endl;*/
}


std::vector<int> PmergeMe::mergeVector(std::vector<int>& vec)
{
    std::vector<PackNumberVector> vecToMerge;
    std::vector<PackNumberVector> vecMerged;

    if (vec.size() < 3)
    {
        mergeVectorLowerThan3(vec);
        return (vec);
    }

    int packs = vec.size() / 2;

    for (int i = 0; i < packs; i ++)
    {
        PackNumberVector aux_packs;
        PackNumberVector minor;
        if (vec[i * 2] < vec[(i * 2) + 1])
        {
            aux_packs.bigger = vec[(i * 2) + 1];
            minor.bigger = vec[i * 2];
            aux_packs.sequence.push_back(minor);
        }
        else
        {
            minor.bigger = vec[(i * 2) + 1];
            aux_packs.bigger = vec[i * 2];
            aux_packs.sequence.push_back(minor);
        }
        comparisonsVector ++;
        vecToMerge.push_back(aux_packs);
    }

    vecToMerge = mergeVectorLoop(vecToMerge);

    std::vector<int> finalVec;

    finalVec = mergeVectorFord_JohnsonInt(vecToMerge);

    if (vec.size() % 2 != 0)
    {
        mergeVectorBinarySearch(finalVec, vec.back());
    }

    return (finalVec);
}

void PmergeMe::mergeVectorLowerThan3(std::vector<int>& vec)
{
    int swap;

    if (vec[0] > vec[1])
    {
        swap = vec[0];
        vec[0] = vec[1];
        vec[1] = swap;
    }
    comparisonsVector ++;
    return;
}

std::vector<PmergeMe::PackNumberVector> PmergeMe::mergeVectorLoop(std::vector<PackNumberVector> vec)
{
    std::vector<PackNumberVector> vecToMerge;
    std::vector<PackNumberVector> vecMerged;

    int packs = vec.size() / 2;

    for (int i = 0; i < packs; i ++)
    {
        PackNumberVector aux_packs;
        PackNumberVector minor;
        if (vec[i * 2].bigger < vec[(i * 2) + 1].bigger)
        {
            aux_packs.bigger = vec[(i * 2) + 1].bigger;
            aux_packs.sequence = vec[(i * 2) + 1].sequence;
            minor.bigger = vec[i * 2].bigger;
            minor.sequence = vec[i * 2].sequence;
            aux_packs.sequence.push_back(minor);
        }
        else
        {
            minor.bigger = vec[(i * 2) + 1].bigger;
            minor.sequence = vec[(i * 2) + 1].sequence;
            aux_packs.bigger = vec[i * 2].bigger;
            aux_packs.sequence = vec[i * 2].sequence;
            aux_packs.sequence.push_back(minor);
        }
        comparisonsVector ++;
        vecToMerge.push_back(aux_packs);
    }

    if (vecToMerge.size() == 1)
    {
        vecMerged = mergeVectorFinalStage(vecToMerge);
    }
    else
    {
        vecMerged = mergeVectorLoop(vecToMerge);
        vecMerged = mergeVectorFord_JohnsonPackNumberVector(vecMerged);
    }

    if (vec.size() % 2 != 0)
    {
        mergeVectorBinarySearch(vecMerged, vec.back());
    }

    return (vecMerged);
}

std::vector<PmergeMe::PackNumberVector> PmergeMe::mergeVectorFinalStage(std::vector<PackNumberVector> vec)
{
    std::vector<PackNumberVector> vecMerged;
    PackNumberVector last;


    last = vec.back().sequence.back();
    vec.back().sequence.pop_back();

    vecMerged.push_back(last);
    vecMerged.push_back(vec[0]);

    return (vecMerged);
}

void PmergeMe::mergeVectorBinarySearch(std::vector<int> &vec, int number)
{
    int i_max = vec.size() - 1;
    int i_min = 0;
    int i;

    while (i_min <= i_max)
    {
        i = (i_max + i_min) / 2;
        if (number < vec[i])
        {
            i_max = i - 1;
        }
        else
        {
            i_min = i + 1;
        }
        comparisonsVector++;
    }
    vec.insert(vec.begin() + i_min, number);
}

void PmergeMe::mergeVectorBinarySearch(std::vector<PackNumberVector> &vec, PackNumberVector number)
{
    int i_max = vec.size() - 1;
    int i_min = 0;
    int i;

    while (i_min <= i_max)
    {
        i = (i_max + i_min) / 2;
        if (number.bigger < vec[i].bigger)
        {
            i_max = i - 1;
        }
        else
        {
            i_min = i + 1;
        }
        comparisonsVector++;
    }
    vec.insert(vec.begin() + i_min, number);
}

void PmergeMe::mergeVectorBinarySearch(std::vector<PackNumberVector> &vec, int end, PackNumberVector number)
{
    int i_max = end;
    int i_min = 0;
    int i;

    while (i_min <= i_max)
    {
        i = (i_max + i_min) / 2;

        if (number.bigger < vec[i].bigger)
        {
            i_max = i - 1;
        }
        else
        {
            i_min = i + 1;
        }
        comparisonsVector++;
    }
    vec.insert(vec.begin() + i_min, number);
}

std::vector<PmergeMe::PackNumberVector> PmergeMe::mergeVectorFord_JohnsonPackNumberVector(std::vector<PackNumberVector> vec)
{

    for (size_t i = 0; i < vec.size(); i ++)
    {
        vec[i].index = i;
    }

    int size = vec.size();
    int count = 0;
    int i = 0;
    int i_end = 0;
    int i_start = 0;
    int i_start_1 = 1;
    int i_start_2 = 0;

    while (count < size)
    {
        i_end = i_start ++;
        i_start = i_start_1 + (2 * i_start_2);
        i_start_2 = i_start_1;
        i_start_1 = i_start;
        if (i_start > size)
        {
            i = size - 1;
        }
        else
        {
            i = i_start - 1;
        }

        //i == 0 en este caso
        if (i_end == 0)
        {
            PackNumberVector last;
            last = vec[i].sequence.back();
            last.index = -1;
            vec[i].sequence.pop_back();
            vec.insert(vec.begin(), last);
            count ++;
            continue ;
        }
        while ((i - i_end) >= 0)
        {
            PackNumberVector toMove;
            size_t j;
            for (j = i_end; j < vec.size(); j ++)
            {
                if (vec[j].index == i)
                {
                    break;
                }
            }

            toMove = vec[j].sequence.back();
            vec[j].sequence.pop_back();

            mergeVectorBinarySearch(vec, j - 1, toMove);

            i --;
            count ++;
        }
    }
    return (vec);
}

std::vector<int> PmergeMe::mergeVectorFord_JohnsonInt(std::vector<PackNumberVector> vec)
{
    for (size_t i = 0; i < vec.size(); i ++)
    {
        vec[i].index = i;
    }

    int size = vec.size();
    int count = 0;
    int i = 0;
    int i_end = 0;
    int i_start = 0;
    int i_start_1 = 1;
    int i_start_2 = 0;

    while (count < size)
    {
        i_end = i_start ++;
        i_start = i_start_1 + (2 * i_start_2);
        i_start_2 = i_start_1;
        i_start_1 = i_start;
        if (i_start > size)
        {
            i = size - 1;
        }
        else
        {
            i = i_start - 1;
        }

        if (i_end == 0)
        {
            PackNumberVector last;
            last = vec[i].sequence.back();
            last.index = -1;
            vec[i].sequence.pop_back();
            vec.insert(vec.begin(), last);
            count ++;
            continue ;
        }
        while ((i - i_end) >= 0)
        {
            PackNumberVector toMove;
            size_t j;

            for (j = i_end; j < vec.size(); j ++)
            {
                if (vec[j].index == i)
                {
                    break;
                }
            }
            toMove = vec[j].sequence.back();
            toMove.index = -1;
            vec[j].sequence.pop_back();

            mergeVectorBinarySearch(vec, j - 1, toMove);

            i --;
            count ++;
        }
    }
    std::vector<int> vecMerge;
    for (size_t j = 0; j < vec.size(); j ++)
    {
        vecMerge.push_back(vec[j].bigger);
    }
    return (vecMerge);
}

//fdsfd
//////Aquiqyuqyuqyuqyuyuquyq

void PmergeMe::sortDeque(std::deque<int>& vec, const char **&argv)
{
    std::size_t i = 1;

    vec.clear();
    while (argv[i] != NULL)
    {
        vec.push_back(std::atoi(argv[i]));
        i ++;
    }

    std::cout << "Before: ";
    if (vec.size() > 50)
    {
        for (std::size_t x = 0; x < 4; x ++)
        {
            std::cout << vec[x] << " ";
        }
        std::cout << "[...]";
    }
    else
    {
        for (std::size_t x = 0; x < vec.size(); x ++)
        {
            std::cout << vec[x] << " ";
        }
    }
    std::cout << std::endl;


    //See every number unsorted
    /*for (std::size_t x = 0; x < vec.size(); x ++)
    {
        std::cout << vec[x] << " ";
    }
    std::cout << std::endl;*/


    vec = mergeDeque(vec);

    

    
    std::cout << "After:  ";
    if (vec.size() > 5)
    {
        for (std::size_t x = 0; x < 4; x ++)
        {
            std::cout << vec[x] << " ";
        }
        std::cout << "[...]";
    }
    else
    {
        for (std::size_t x = 0; x < vec.size(); x ++)
        {
            std::cout << vec[x] << " ";
        }
    }
    std::cout << std::endl;

    //See every number sorted
    /*for (std::size_t x = 0; x < vec.size(); x ++)
    {
        std::cout << vec[x] << " ";
    }
    std::cout << std::endl;*/
}


std::deque<int> PmergeMe::mergeDeque(std::deque<int>& vec)
{
    std::deque<PackNumberDeque> vecToMerge;
    std::deque<PackNumberDeque> vecMerged;

    if (vec.size() < 3)
    {
        mergeDequeLowerThan3(vec);
        return (vec);
    }

    int packs = vec.size() / 2;

    for (int i = 0; i < packs; i ++)
    {
        PackNumberDeque aux_packs;
        PackNumberDeque minor;
        if (vec[i * 2] < vec[(i * 2) + 1])
        {
            aux_packs.bigger = vec[(i * 2) + 1];
            minor.bigger = vec[i * 2];
            aux_packs.sequence.push_back(minor);
        }
        else
        {
            minor.bigger = vec[(i * 2) + 1];
            aux_packs.bigger = vec[i * 2];
            aux_packs.sequence.push_back(minor);
        }
        comparisonsDeque ++;
        vecToMerge.push_back(aux_packs);
    }

    vecToMerge = mergeDequeLoop(vecToMerge);

    std::deque<int> finalVec;

    finalVec = mergeDequeFord_JohnsonInt(vecToMerge);

    if (vec.size() % 2 != 0)
    {
        mergeDequeBinarySearch(finalVec, vec.back());
    }

    return (finalVec);
}

void PmergeMe::mergeDequeLowerThan3(std::deque<int>& vec)
{
    int swap;

    if (vec[0] > vec[1])
    {
        swap = vec[0];
        vec[0] = vec[1];
        vec[1] = swap;
    }
    comparisonsDeque ++;
    return;
}

std::deque<PmergeMe::PackNumberDeque> PmergeMe::mergeDequeLoop(std::deque<PackNumberDeque> vec)
{
    std::deque<PackNumberDeque> vecToMerge;
    std::deque<PackNumberDeque> vecMerged;

    int packs = vec.size() / 2;

    for (int i = 0; i < packs; i ++)
    {
        PackNumberDeque aux_packs;
        PackNumberDeque minor;
        if (vec[i * 2].bigger < vec[(i * 2) + 1].bigger)
        {
            aux_packs.bigger = vec[(i * 2) + 1].bigger;
            aux_packs.sequence = vec[(i * 2) + 1].sequence;
            minor.bigger = vec[i * 2].bigger;
            minor.sequence = vec[i * 2].sequence;
            aux_packs.sequence.push_back(minor);
        }
        else
        {
            minor.bigger = vec[(i * 2) + 1].bigger;
            minor.sequence = vec[(i * 2) + 1].sequence;
            aux_packs.bigger = vec[i * 2].bigger;
            aux_packs.sequence = vec[i * 2].sequence;
            aux_packs.sequence.push_back(minor);
        }
        comparisonsDeque ++;
        vecToMerge.push_back(aux_packs);
    }

    if (vecToMerge.size() == 1)
    {
        vecMerged = mergeDequeFinalStage(vecToMerge);
    }
    else
    {
        vecMerged = mergeDequeLoop(vecToMerge);
        vecMerged = mergeDequeFord_JohnsonPackNumberDeque(vecMerged);
    }

    if (vec.size() % 2 != 0)
    {
        mergeDequeBinarySearch(vecMerged, vec.back());
    }

    return (vecMerged);
}

std::deque<PmergeMe::PackNumberDeque> PmergeMe::mergeDequeFinalStage(std::deque<PackNumberDeque> vec)
{
    std::deque<PackNumberDeque> vecMerged;
    PackNumberDeque last;


    last = vec.back().sequence.back();
    vec.back().sequence.pop_back();

    vecMerged.push_back(last);
    vecMerged.push_back(vec[0]);

    return (vecMerged);
}

void PmergeMe::mergeDequeBinarySearch(std::deque<int> &vec, int number)
{
    int i_max = vec.size() - 1;
    int i_min = 0;
    int i;

    while (i_min <= i_max)
    {
        i = (i_max + i_min) / 2;
        if (number < vec[i])
        {
            i_max = i - 1;
        }
        else
        {
            i_min = i + 1;
        }
        comparisonsDeque++;
    }
    vec.insert(vec.begin() + i_min, number);
}

void PmergeMe::mergeDequeBinarySearch(std::deque<PackNumberDeque> &vec, PackNumberDeque number)
{
    int i_max = vec.size() - 1;
    int i_min = 0;
    int i;

    while (i_min <= i_max)
    {
        i = (i_max + i_min) / 2;
        if (number.bigger < vec[i].bigger)
        {
            i_max = i - 1;
        }
        else
        {
            i_min = i + 1;
        }
        comparisonsDeque++;
    }
    vec.insert(vec.begin() + i_min, number);
}

void PmergeMe::mergeDequeBinarySearch(std::deque<PackNumberDeque> &vec, int end, PackNumberDeque number)
{
    int i_max = end;
    int i_min = 0;
    int i;

    while (i_min <= i_max)
    {
        i = (i_max + i_min) / 2;

        if (number.bigger < vec[i].bigger)
        {
            i_max = i - 1;
        }
        else
        {
            i_min = i + 1;
        }
        comparisonsDeque++;
    }
    vec.insert(vec.begin() + i_min, number);
}

std::deque<PmergeMe::PackNumberDeque> PmergeMe::mergeDequeFord_JohnsonPackNumberDeque(std::deque<PackNumberDeque> vec)
{

    for (size_t i = 0; i < vec.size(); i ++)
    {
        vec[i].index = i;
    }

    int size = vec.size();
    int count = 0;
    int i = 0;
    int i_end = 0;
    int i_start = 0;
    int i_start_1 = 1;
    int i_start_2 = 0;

    while (count < size)
    {
        i_end = i_start ++;
        i_start = i_start_1 + (2 * i_start_2);
        i_start_2 = i_start_1;
        i_start_1 = i_start;
        if (i_start > size)
        {
            i = size - 1;
        }
        else
        {
            i = i_start - 1;
        }

        //i == 0 en este caso
        if (i_end == 0)
        {
            PackNumberDeque last;
            last = vec[i].sequence.back();
            vec[i].sequence.pop_back();
            vec.insert(vec.begin(), last);
            count ++;
            continue ;
        }
        while ((i - i_end) >= 0)
        {
            PackNumberDeque toMove;
            size_t j;
            for (j = i_end; j < vec.size(); j ++)
            {
                if (vec[j].index == i)
                {
                    break;
                }
            }

            toMove = vec[j].sequence.back();
            vec[j].sequence.pop_back();

            mergeDequeBinarySearch(vec, j - 1, toMove);

            i --;
            count ++;
        }
    }
    return (vec);
}

std::deque<int> PmergeMe::mergeDequeFord_JohnsonInt(std::deque<PackNumberDeque> vec)
{
    for (size_t i = 0; i < vec.size(); i ++)
    {
        vec[i].index = i;
    }

    int size = vec.size();
    int count = 0;
    int i = 0;
    int i_end = 0;
    int i_start = 0;
    int i_start_1 = 1;
    int i_start_2 = 0;

    while (count < size)
    {
        i_end = i_start ++;
        i_start = i_start_1 + (2 * i_start_2);
        i_start_2 = i_start_1;
        i_start_1 = i_start;
        if (i_start > size)
        {
            i = size - 1;
        }
        else
        {
            i = i_start - 1;
        }

        if (i_end == 0)
        {
            PackNumberDeque last;
            last = vec[i].sequence.back();
            last.index = -1;
            vec[i].sequence.pop_back();
            vec.insert(vec.begin(), last);
            count ++;
            continue ;
        }
        while ((i - i_end) >= 0)
        {
            PackNumberDeque toMove;
            size_t j;

            for (j = i_end; j < vec.size(); j ++)
            {
                if (vec[j].index == i)
                {
                    break;
                }
            }
            toMove = vec[j].sequence.back();
            vec[j].sequence.pop_back();

            mergeDequeBinarySearch(vec, j - 1, toMove);

            i --;
            count ++;
        }
    }
    std::deque<int> vecMerge;
    for (size_t j = 0; j < vec.size(); j ++)
    {
        vecMerge.push_back(vec[j].bigger);
    }
    return (vecMerge);
}



PmergeMe::~PmergeMe()
{
    std::cout << "Default destructor of PmergeMe" << std::endl;
}

