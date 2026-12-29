#ifndef _LOG_H_
#define _LOG_H_

class LOG
{
public:
    virtual ~LOG();
    virtual void AppendTrace(void *text);
};

#endif
