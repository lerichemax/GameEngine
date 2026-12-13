#pragma once

#define SAFE_DELETE(ptr) \
	if (ptr != nullptr) \
	{\
		delete(ptr);\
		ptr = nullptr;\
	}\

#define IS_VALID(ptr) (ptr != nullptr) \

#define NULL_ENTITY -1