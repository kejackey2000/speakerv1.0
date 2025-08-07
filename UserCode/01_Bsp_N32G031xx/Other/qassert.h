/**
  @file    qassert.h
  @brief   预处理器开关(__QASSERT)禁用或启用检查断言
  禁用断言通常是不可取的，_特别是在生产代码中__。
  相反，断言处理程序Q_onAssert()应该非常仔细地设计和测试。
  @author  Application-Suzhou Team
  @version 2022-10-12, V1.0.0
  Copyright (C), 2022-2030, Allen.Bi
**/
#ifndef QASSERT_H
#define QASSERT_H

/* Includes ------------------------------------------------------------------*/
#include "includes.h"

#ifdef __cplusplus
    extern "C" {
#endif




#define Q_NORETURN void
	

/**
* @brief  为该文件中的断言定义文件名(使用' __FILE__ ')
* @retval None
*/
#if __QASSERT
	#define Q_DEFINE_THIS_FILE Q_DEFINE_THIS_MODULE(__FILE__)
#else
	#define Q_DEFINE_THIS_FILE Q_DEFINE_THIS_MODULE(__FILE__)
#endif

/**
* @brief  在此文件中为断言定义用户指定的模块名称
* @param  name_ : 表示模块名的字符串常量
* @retval None
*/
#if __QASSERT
#define Q_DEFINE_THIS_MODULE(name_) static char const Q_this_module_[] = name_;
#else
	#define Q_DEFINE_THIS_MODULE(name_)
#endif

/**
* @brief  使用用户指定ID号的通用断言。
* @param  id_   : 断言的ID号(在模块内是唯一的)
* @param  expr_ : 检验布尔表达式
* @retval None
*/
#if __QASSERT
	#define Q_ASSERT_ID(id_, expr_) ((expr_) ? ((void)0) : Q_onAssert(&Q_this_module_[0], (id_)))
#else
	#define Q_ASSERT_ID(id_, expr_) ((void)0)
#endif
// id_ : 使用__LINE__
#define Q_ASSERT(expr_) Q_ASSERT_ID(__LINE__, (expr_))



/**
* @brief  断言使用用户指定的ID，用于代码中的错误路径
* @param  id_   : 断言的ID号(在模块内是唯一的)
* @retval None
*/
#if __QASSERT
	#define Q_ERROR_ID(id_) Q_onAssert(&Q_this_module_[0], (id_))
#else
	#define Q_ERROR_ID(id_) ((void)0)
#endif
// id_ : 使用__LINE__
#define Q_ERROR() Q_ERROR_ID(__LINE__)
	


/**
* @brief  使用用户指定ID号的通用断言，总是计算' expr_ '表达式。
* @param  id_   : 断言的ID号(在模块内是唯一的)
* @param  expr_ : 检验布尔表达式
* @retval None
*/
#if __QASSERT
	#define Q_ALLEGE_ID(id_, expr_) Q_ASSERT_ID((id_), (expr_))
#else
	#define Q_ALLEGE_ID(id_, expr_) ((void)(expr_))
#endif
// id_ : 使用__LINE__
#define Q_ALLEGE(expr_) Q_ALLEGE_ID(__LINE__, (expr_))



/**
* @brief  用于检查先决条件的断言。
* @param  id_   : 断言的ID号(在模块内是唯一的)
* @param  expr_ : 检验布尔表达式
* @retval None
*/
#define Q_REQUIRE_ID(id_, expr_) Q_ASSERT_ID((id_), (expr_))
// id_ : 使用__LINE__
#define Q_REQUIRE(expr_)         Q_REQUIRE_ID(__LINE__, (expr_))


/**
* @brief  用于检查后置条件的断言。
* @param  id_   : 断言的ID号(在模块内是唯一的)
* @param  expr_ : 检验布尔表达式
* @retval None
*/
#define Q_ENSURE_ID(id_, expr_) Q_ASSERT_ID((id_), (expr_))
// id_ : 使用__LINE__
#define Q_ENSURE(expr_) Q_ENSURE_ID(__LINE__, (expr_))



/**
* @brief  用于检查不变量的断言。。
* @param  id_   : 断言的ID号(在模块内是唯一的)
* @param  expr_ : 检验布尔表达式
* @retval None
*/
#define Q_INVARIANT_ID(id_, expr_) Q_ASSERT_ID((id_), (expr_))
// id_ : 使用__LINE__
#define Q_INVARIANT(expr_) Q_INVARIANT_ID(__LINE__, (expr_))



/**
* @brief  静态(编译时)断言
  这种类型的断言会故意导致编译时错误
* @param  expr_ : 检验布尔表达式
* @retval 1 -1(这时编译会报错)
*/
#define Q_ASSERT_STATIC(expr_) extern char Q_static_assert_[(expr_) ? 1 : -1]
// 静态(编译时)断言
#define Q_ASSERT_COMPILE(expr_) Q_ASSERT_STATIC(expr_)


/**
* @brief  Q_onAssert
* @param  module : 模块名称
* @param  loc    : 断言在模块中的位置，行号或用户指定的id号。
* @retval None
*/
void Q_onAssert(char const * const module, unsigned short const loc);

	
#ifdef __cplusplus
    }
#endif

#endif 
