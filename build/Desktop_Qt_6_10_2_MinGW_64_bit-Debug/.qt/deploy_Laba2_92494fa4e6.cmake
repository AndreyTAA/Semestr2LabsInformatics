include("D:/Laba2/build/Desktop_Qt_6_10_2_MinGW_64_bit-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/Laba2-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "D:/Laba2/build/Desktop_Qt_6_10_2_MinGW_64_bit-Debug/Laba2.exe"
    GENERATE_QT_CONF
)
