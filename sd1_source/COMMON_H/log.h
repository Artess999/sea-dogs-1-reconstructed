#ifndef _LOG_H_
#define _LOG_H_

// The log object the exception handlers write their function names to.
class LOG
{
public:
    virtual ~LOG();
    virtual void AppendTrace(void *text);
};

#endif
