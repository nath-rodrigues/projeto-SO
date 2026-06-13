include("C:/teste/Projeto-Nicolas_Nathalia/build/Desktop_Qt_6_10_0_MinGW_64_bit-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/Projeto-Nicolas_Nathalia-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "C:/teste/Projeto-Nicolas_Nathalia/build/Desktop_Qt_6_10_0_MinGW_64_bit-Debug/Projeto-Nicolas_Nathalia.exe"
    GENERATE_QT_CONF
)
