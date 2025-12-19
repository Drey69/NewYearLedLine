/*
 * maincpp.hpp
 *
 *  Created on: 23 нояб. 2021 г.
 *      Author: AnderyP
 */

#ifndef INC_MAINCPP_HPP_
#define INC_MAINCPP_HPP_

bool but1();
bool but2();

#ifdef __cplusplus
extern "C" {
#endif

void init();
void loop();
void blowEffect(int num, int count);


#ifdef __cplusplus
}
#endif


#endif /* INC_MAINCPP_HPP_ */
