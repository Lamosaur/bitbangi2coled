#ifndef macros_h
#define macros_h


#define FUNC_EXECUTE_AND_CHECK(func, ret) \
    do { \
        ECODE ecode = func; \
        if (ecode != ECODE_OK) { \
            return ret; \
        } \
    } while (0)
      /*I2C ports definition */

      
#endif