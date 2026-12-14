#include <random>

#include "cosmic/Objects/ObjectId.hpp"

// Spooky anon namespace
namespace
{
    thread_local std::mt19937_64 g_generator = []
    {
        std::random_device device;

        std::seed_seq seed{
            device(), device(),
            device(), device(),
            device(), device(),
            device(), device()
        };

        return std::mt19937_64{seed};
    }();
}

ObjId newRandom()
{
    ObjId id;

    do { id = g_generator(); } while (id == INVALID_OBJ);
    return id;
}