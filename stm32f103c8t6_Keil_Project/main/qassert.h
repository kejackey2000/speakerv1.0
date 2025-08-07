/**
  @file    drv_Drying.h
  @brief   This file contains all the function prototypes for the drv_Drying.c file
  @author  Application-Suzhou Team
  @version 2022-06-17, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef _QASSERT_H_
#define _QASSERT_H_

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
////////////////////////////////////////////////////////////////////////////////


/* define --------------------------------------------------------------------*/
/////
#ifndef Q_NORETURN
	#define Q_NORETURN void
#endif
////////////////////////////////////////////////////////////////////////////////

/////
#define Q_DEFINE_THIS_FILE Q_DEFINE_THIS_MODULE(__FILE__)

/////
#ifndef Q_NASSERT
	#define Q_DEFINE_THIS_MODULE(name_) \
		static char const Q_this_module_[] = name_;
#endif
	
/////
#ifndef Q_NASSERT
	#define Q_ASSERT_ID(id_, expr_) ((expr_) \
		? ((void)0) : Q_onAssert(&Q_this_module_[0], (id_)))
#endif
		
/////
#ifndef Q_NASSERT
	#define Q_ERROR_ID(id_) Q_onAssert(&Q_this_module_[0], (id_))
#endif
		
/////
#ifndef Q_NASSERT
	#define Q_ALLEGE_ID(id_, expr_) Q_ASSERT_ID((id_), (expr_))
#endif

/////
#define Q_REQUIRE_ID(id_, expr_) Q_ASSERT_ID((id_), (expr_))

/////
#define Q_REQUIRE(expr_) Q_REQUIRE_ID(__LINE__, (expr_))

/////
#define Q_ENSURE_ID(id_, expr_) Q_ASSERT_ID((id_), (expr_))
		
/////
#define Q_ENSURE(expr_) Q_ENSURE_ID(__LINE__, (expr_))

/////
#define Q_INVARIANT_ID(id_, expr_) Q_ASSERT_ID((id_), (expr_))

/////
#define Q_INVARIANT(expr_) Q_INVARIANT_ID(__LINE__, (expr_))

/////
#define Q_ASSERT(expr_) Q_ASSERT_ID(__LINE__, (expr_))

/////
#define Q_ERROR() Q_ERROR_ID(__LINE__)

/////
#define Q_ALLEGE(expr_) Q_ALLEGE_ID(__LINE__, (expr_))

/////
#define Q_ASSERT_STATIC(expr_) extern char Q_static_assert_[(expr_) ? 1 : -1]

/////
#define Q_ASSERT_COMPILE(expr_) Q_ASSERT_STATIC(expr_)

/////
Q_NORETURN Q_onAssert(
    char const * module,
    int location);

#endif
