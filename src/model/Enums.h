#ifndef ENUMS_H
#define ENUMS_H

enum class ExposureUnit {
    μs,
    ms
};

enum class SlewDirection {
    left,
    right,
    up,
    down
};

enum class MountState {
    idle,
    gotoInProgress,
    slewInProgress
};

#endif // ENUMS_H