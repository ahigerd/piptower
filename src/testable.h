#ifndef PIP_TESTABLE_H
#define PIP_TESTABLE_H

#ifdef TEST_BUILD
#define TEST_ONLY public
#else
#define TEST_ONLY private
#endif

#endif
