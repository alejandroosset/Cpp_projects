#include "PmergeMe.hpp"

// Constructors and destructors
PmergeMe::PmergeMe()
{}

PmergeMe::~PmergeMe()
{}
PmergeMe::PmergeMe(const PmergeMe& other) : vec(other.vec), deque(other.deque)
{}
PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        this->vec = other.vec;
        this->deque = other.deque;
    }
    return *this;
}
//Auxiliar functions
void ParseInput(int ac, char *av[])
{
    char *endptr = NULL;
    long num;
    int i = 1;
    if(ac <= 2)
        throw std::invalid_argument("Invalid number of arguments.");
    while (av[i])
    {
        num = strtol(av[i], &endptr, 10);
        if(*endptr)
            throw std::invalid_argument("The argument is not a number.");
        if(num < 1)
            throw std::invalid_argument("The numbers must be positive.");
        if(num > __INT_MAX__)
            throw std::invalid_argument("The number is outside int range.");
        i++;
    }
}

// Vector functions
void PmergeMe::CreateVec(int ac, char *av[])
{
    int i = 1;
    int id = 1;

    
    while (i < ac - 1)
    {
        Element first;
        Element second;

        first.value = std::atoi(av[i]);
        first.id = id;
        second.value = std::atoi(av[i + 1]);
        second.id = id;

        this->vec.push_back(first);
        this->vec.push_back(second);

        i += 2;
        id++;
    }

    if (i <= ac - 1)
    {
        Element pend;
        pend.value = std::atoi(av[i]);
        pend.id = 0;
        this->vec.push_back(pend);
    }
}

void PmergeMe::SortPairsVec()
{
    for (size_t i = 0; i + 1 < this->vec.size(); i += 2)
    {
        if (this->vec[i].id == this->vec[i + 1].id
            && this->vec[i].value > this->vec[i + 1].value)
        {
            int tmp = this->vec[i].value;
            this->vec[i].value = this->vec[i + 1].value;
            this->vec[i + 1].value = tmp;
        }
    }
}

std::size_t PmergeMe::FindInsertPositionVec(const std::vector<Element> &chain, std::size_t right, int value)
{
    std::size_t left = 0;
    while (left < right)
    {
        const std::size_t middle = left + (right - left) / 2;
        if (chain[middle].value < value)
            left = middle + 1;
        else
            right = middle;
    }
    return left;
}

std::size_t PmergeMe::FindElementPositionVec(const std::vector<Element> &chain,
    std::size_t id)
{
    for (std::size_t i = 0; i < chain.size(); ++i)
    {
        if (chain[i].id == id)
            return i;
    }
    return chain.size();
}

void PmergeMe::SplitPairsVec(const std::vector<Element> &values, std::vector<Element> &Winners, std::vector<Element> &Losers)
{
    for (std::size_t i = 0; i + 1 < values.size(); i += 2)
    {
        if (values[i].value > values[i + 1].value)
        {
            Winners.push_back(values[i]);
            Losers.push_back(values[i + 1]);
        }
        else
        {
            Winners.push_back(values[i + 1]);
            Losers.push_back(values[i]);
        }
    }
}

void PmergeMe::BuildPendingVec(const std::vector<Element> &Winners, const std::vector<Element> &originalWinners, const std::vector<Element> &Losers, std::vector<Element> &pending)
{
    for (std::size_t i = 0; i < Winners.size(); ++i)
    {
        const std::size_t pair = FindElementPositionVec(originalWinners,
            Winners[i].id);
        pending.push_back(Losers[pair]);
    }
}

void PmergeMe::InsertPendingVec(std::vector<Element> &chain, const std::vector<Element> &pending, const std::vector<Element> &Winners)
{
    std::size_t inserted = 1;
    std::size_t previousJacob = 1;
    std::size_t jacob = 3;

    while (inserted < pending.size())
    {
        const std::size_t end = jacob < pending.size()
            ? jacob : pending.size();

        for (std::size_t index = end; index > inserted; --index)
        {
            const std::size_t current = index - 1;
            std::size_t right = chain.size();

            if (current < Winners.size())
            {
                const std::size_t winner = FindElementPositionVec(chain,
                    Winners[current].id);
                right = winner;
            }

            const std::size_t position = FindInsertPositionVec(chain,
                right, pending[current].value);
            chain.insert(chain.begin() + position, pending[current]);
        }

        inserted = end;
        if (inserted == pending.size())
            break;

        const std::size_t maximum = std::numeric_limits<std::size_t>::max();
        const std::size_t next = previousJacob > (maximum - jacob) / 2
            ? pending.size() : jacob + 2 * previousJacob;
        previousJacob = jacob;
        jacob = next;
    }
}

void PmergeMe::SortVector(std::vector<Element> &values)
{
    if (values.size() < 2)
        return;

    std::vector<Element> Winners;
    std::vector<Element> Losers;
    SplitPairsVec(values, Winners, Losers);

    const std::vector<Element> originalWinners(Winners);
    SortVector(Winners);

    std::vector<Element> pending;
    BuildPendingVec(Winners, originalWinners, Losers, pending);

    if (values.size() % 2 != 0)
        pending.push_back(values.back());

    std::vector<Element> chain(Winners);
    chain.insert(chain.begin(), pending[0]);
    InsertPendingVec(chain, pending, Winners);
    values.swap(chain);
}

void PmergeMe::printVec() const
{
    for (size_t i = 0; i < this->vec.size(); i++)
        std::cout << " " << this->vec[i].value ;
    std::cout << std::endl;
}

// Deque functions
void PmergeMe::CreatDeq(int ac, char *av[])
{
    int i = 1;
    int id = 1;

    
    while (i < ac - 1)
    {
        Element first;
        Element second;

        first.value = std::atoi(av[i]);
        first.id = id;
        second.value = std::atoi(av[i + 1]);
        second.id = id;

        this->deque.push_back(first);
        this->deque.push_back(second);

        i += 2;
        id++;
    }

    if (i <= ac - 1)
    {
        Element pend;
        pend.value = std::atoi(av[i]);
        pend.id = 0;
        this->vec.push_back(pend);
    }
}

void PmergeMe::SortPairsDeq()
{
    for (size_t i = 0; i + 1 < this->deque.size(); i += 2)
    {
        if (this->deque[i].id == this->deque[i + 1].id
            && this->deque[i].value > this->deque[i + 1].value)
        {
            int tmp = this->deque[i].value;
            this->deque[i].value = this->deque[i + 1].value;
            this->deque[i + 1].value = tmp;
        }
    }
}

std::size_t PmergeMe::FindInsertPositionDeq(const std::deque<Element> &chain, std::size_t right, int value)
{
    std::size_t left = 0;
    while (left < right)
    {
        const std::size_t middle = left + (right - left) / 2;
        if (chain[middle].value < value)
            left = middle + 1;
        else
            right = middle;
    }
    return left;
}

std::size_t PmergeMe::FindElementPositionDeq(const std::deque<Element> &chain,
    std::size_t id)
{
    for (std::size_t i = 0; i < chain.size(); ++i)
    {
        if (chain[i].id == id)
            return i;
    }
    return chain.size();
}

void PmergeMe::SplitPairsDeq(const std::deque<Element> &values, std::deque<Element> &Winners, std::deque<Element> &Losers)
{
    for (std::size_t i = 0; i + 1 < values.size(); i += 2)
    {
        if (values[i].value > values[i + 1].value)
        {
            Winners.push_back(values[i]);
            Losers.push_back(values[i + 1]);
        }
        else
        {
            Winners.push_back(values[i + 1]);
            Losers.push_back(values[i]);
        }
    }
}

void PmergeMe::BuildPendingDeq(const std::deque<Element> &Winners, const std::deque<Element> &originalWinners, const std::deque<Element> &Losers, std::deque<Element> &pending)
{
    for (std::size_t i = 0; i < Winners.size(); ++i)
    {
        const std::size_t pair = FindElementPositionDeq(originalWinners,
            Winners[i].id);
        pending.push_back(Losers[pair]);
    }
}

void PmergeMe::InsertPendingDeq(std::deque<Element> &chain, const std::deque<Element> &pending, const std::deque<Element> &Winners)
{
    std::size_t inserted = 1;
    std::size_t previousJacob = 1;
    std::size_t jacob = 3;

    while (inserted < pending.size())
    {
        const std::size_t end = jacob < pending.size()
            ? jacob : pending.size();

        for (std::size_t index = end; index > inserted; --index)
        {
            const std::size_t current = index - 1;
            std::size_t right = chain.size();

            if (current < Winners.size())
            {
                const std::size_t winner = FindElementPositionDeq(chain,
                    Winners[current].id);
                right = winner;
            }

            const std::size_t position = FindInsertPositionDeq(chain,
                right, pending[current].value);
            chain.insert(chain.begin() + position, pending[current]);
        }

        inserted = end;
        if (inserted == pending.size())
            break;

        const std::size_t maximum = std::numeric_limits<std::size_t>::max();
        const std::size_t next = previousJacob > (maximum - jacob) / 2
            ? pending.size() : jacob + 2 * previousJacob;
        previousJacob = jacob;
        jacob = next;
    }
}

void PmergeMe::SortDeque(std::deque<Element> &values)
{
    if (values.size() < 2)
        return;

    std::deque<Element> Winners;
    std::deque<Element> Losers;
    SplitPairsDeq(values, Winners, Losers);

    const std::deque<Element> originalWinners(Winners);
    SortDeque(Winners);

    std::deque<Element> pending;
    BuildPendingDeq(Winners, originalWinners, Losers, pending);

    if (values.size() % 2 != 0)
        pending.push_back(values.back());

    std::deque<Element> chain(Winners);
    chain.insert(chain.begin(), pending[0]);
    InsertPendingDeq(chain, pending, Winners);
    values.swap(chain);
}
// void PmergeMe::printDeq() const
// {
//     for (size_t i = 0; i < this->deque.size(); i++)
//         std::cout << " " << this->deque[i].value ;
//     std::cout << std::endl;
// }
void PmergeMe::run(int ac, char *av[])
{
    ParseInput(ac, av);
    this->CreateVec(ac, av);

    std::cout << "Before:";
    const std::clock_t start = std::clock();
    this->printVec();
    SortVector(this->vec);
    const std::clock_t end = std::clock();
    std::cout << "After:";
    this->printVec();

    this->CreatDeq(ac, av);
    const std::clock_t startDeq = std::clock();
    SortDeque(this->deque);
    const std::clock_t endDeq = std::clock();
    std::cout <<  "Time to proccess a range of " << this->vec.size() 
    <<" elements with std::vector : " << 1000.0*(end - start) / CLOCKS_PER_SEC << " us" << std::endl;
    std::cout <<  "Time to proccess a range of " << this->deque.size() 
    <<" elements with std::vector : " << 1000.0*(endDeq - startDeq) / CLOCKS_PER_SEC << " us" << std::endl;
}