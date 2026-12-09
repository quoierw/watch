SET(SOURCES screens/ui_homePage.c
    screens/ui_menuPage.c
    screens/ui_aboutPage.c
    screens/ui_envPage.c
    ui.c
    ui_helpers.c
    fonts/ui_font_HanYiZhongYuanJian100.c
    fonts/ui_font_HanYiZhongYuanJian18.c
    fonts/ui_font_HanYiZhongYuanJian20.c
    fonts/ui_font_HanYiZhongYuanJian24.c
    fonts/ui_font_HanYiZhongYuanJian30.c
    fonts/ui_font_HanYiZhongYuanJian38.c
    fonts/ui_font_HanYiZhongYuanJian48.c
    fonts/ui_font_HanYiZhongYuanJian80.c
    fonts/ui_font_rlydmbznzjsqgyhjwdttf30.c
    fonts/ui_font_StepHumiTempHeartLightning16.c
    fonts/ui_font_StepHumiTempHeartLightning28.c
    fonts/ui_font_StepHumiTempHeartLightning30.c
    fonts/ui_font_WifiBlePowerSettingBrightness30.c
    fonts/ui_font_WifiBlePowerSettingBrightness34.c
    Func/Src/HWDataAccess.c
    Func/Src/PageManager.c
    Func/Src/StrCalculate.c
    )

add_library(ui ${SOURCES})
