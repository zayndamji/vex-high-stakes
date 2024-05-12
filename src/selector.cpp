#include "main.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

static lv_obj_t *tabview; //tab view region of the screen
static lv_obj_t *qualBtnm; //tab view region of the screen
static lv_obj_t *elimBtnm; //tab view region of the screen
const char *qualBtnmMap[] = {"One","Two","","","","","","","","",""};
const char *elimBtnmMap[] = {"One","Two","","","","","","","","",""};

int qualAutonCount;
int elimAutonCount;
int selectedAuton = -1;

lv_res_t qualBtnmAction(lv_obj_t *btnm, const char *txt){
	printf("qual button: %s released\n", txt);
	controller.print(0,0,"Qual Auton: %s\n", txt);

	for(int i = 0; i < qualAutonCount; i++){
		if(strcmp(txt, qualBtnmMap[i]) == 0){
			selectedAuton = i+1;
		}
	}

	return LV_RES_OK; // return OK because the button matrix is not deleted
}

lv_res_t elimBtnmAction(lv_obj_t *btnm, const char *txt)
{
	printf("elim button: %s released\n", txt);
	controller.print(0,0,"Elim Auton: %s\n", txt);

	for(int i = 0; i < elimAutonCount; i++){
		if(strcmp(txt, elimBtnmMap[i]) == 0){
			selectedAuton = -(i+1);
		}
	}

	return LV_RES_OK; // return OK because the button matrix is not deleted
}

lv_res_t skillsBtnAction(lv_obj_t *btn){
	selectedAuton = 0;
	return LV_RES_OK;
}

void selector(const char **qualAutons, const char **elimAutons) {

	int i = 0;
	do{
		memcpy(&qualBtnmMap[i], &qualAutons[i], sizeof(&qualAutons));
		i++;
	}while(strcmp(qualAutons[i], "") != 0);

	i = 0;
	do{
		memcpy(&elimBtnmMap[i], &elimAutons[i], sizeof(&elimAutons));
		i++;
	}while(strcmp(elimAutons[i], "") != 0);

	qualAutonCount = sizeof(&qualAutons);
	elimAutonCount = sizeof(&elimAutons);

	// lvgl theme
	lv_theme_t *th = lv_theme_alien_init(360, NULL); //Set a HUE value and keep font default RED
	lv_theme_set_current(th);
	// create a tab view object
	tabview = lv_tabview_create(lv_scr_act(), NULL);

	// add 3 tabs (the tabs are page (lv_page) and can be scrolled
	lv_obj_t *qualTab = lv_tabview_add_tab(tabview, "Qualification");
	lv_obj_t *elimTab = lv_tabview_add_tab(tabview, "Elimination");
	lv_obj_t *skillsTab = lv_tabview_add_tab(tabview, "Skills"); 

	int auton = 1;
  	//set default tab
	if(auton < 0){
		lv_tabview_set_tab_act(tabview, 1, LV_ANIM_NONE);
	}else if(auton == 0){
		lv_tabview_set_tab_act(tabview, 2, LV_ANIM_NONE);
	}

	// add content to the tabs
	// button matrix
	qualBtnm = lv_btnm_create(qualTab, NULL);
	lv_btnm_set_map(qualBtnm, qualBtnmMap);
	lv_btnm_set_action(qualBtnm, qualBtnmAction);
	lv_btnm_set_toggle(qualBtnm, true, abs(auton)-1);
	lv_obj_set_size(qualBtnm, 450, 50);
	lv_obj_set_pos(qualBtnm, 0, 100);
	lv_obj_align(qualBtnm, NULL, LV_ALIGN_CENTER, 0, 0); 

	// elim tab
	elimBtnm = lv_btnm_create(elimTab, NULL);
	lv_btnm_set_map(elimBtnm, elimBtnmMap);
	lv_btnm_set_action(elimBtnm, *elimBtnmAction);
	lv_btnm_set_toggle(elimBtnm, true, abs(auton)-1);
	lv_obj_set_size(elimBtnm, 450, 50);
	lv_obj_set_pos(elimBtnm, 0, 100);
	lv_obj_align(elimBtnm, NULL, LV_ALIGN_CENTER, 0, 0);  

	// skills tab
	lv_obj_t *skillsBtn = lv_btn_create(skillsTab, NULL);
	lv_obj_t *label = lv_label_create(skillsBtn, NULL);
	lv_label_set_text(label, "Skills");
	lv_btn_set_action(skillsBtn, LV_BTN_ACTION_CLICK, *skillsBtnAction);
	lv_obj_set_size(skillsBtn, 450, 50);
	lv_obj_set_pos(skillsBtn, 0, 100);
	lv_obj_align(skillsBtn, NULL, LV_ALIGN_CENTER, 0, 0);  
}