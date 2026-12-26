/* The filters that change the finished picture. */
#ifndef CLASSCFILTER_TAG_H
#define CLASSCFILTER_TAG_H

#include "types.h"

/* only what other files use */
class classCFILTER_TAG {
public:
    void initialize();
    void roomInit();
    void Filter_main();
};

extern classCFILTER_TAG cFilter_tag;

#endif
