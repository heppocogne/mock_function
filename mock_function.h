#include <functional>


template<typename R>
class mock_function;


template<typename R, typename ...ArgTypes>
class mock_function<R(ArgTypes...)>
{
    std::function<R(ArgTypes...)> f;
    int count = 0;

public:
    mock_function() {};
    mock_function(const std::function<R(ArgTypes...)>& _f)
    {
        init(_f);
    };

    void init(const std::function<R(ArgTypes...)>& _f)
    {
        count = 0;
        f = _f;
    }

    void reset_count()
    {
        count = 0;
    }

    int get_count()
    {
        return count;
    }

    bool is_invoked()
    {
        return 0 < count;
    }

    R operator()(ArgTypes... args)
    {
        count++;
        return f(args...);
    }
};
