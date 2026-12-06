#include "MT.h"

MT::MT() : _gen(std::random_device{}()), _unif(0.0, 1.0), _norm(0.0, 1.0) {}

MT& MT::instance() {
    static MT inst;
    return inst;
}

double MT::rand_unif() {
    MT& m = instance();
    return m._unif(m._gen);
}

double MT::rand_norm() {
    MT& m = instance();
    return m._norm(m._gen);
}
