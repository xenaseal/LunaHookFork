# Changed from OLD due to newer version of CMake
cmake_policy(SET CMP0037 NEW)

include_directories(../)
add_library(extpch text.cpp)
target_precompile_headers(extpch PUBLIC extpch.h)

set(disttarget "${CMAKE_SOURCE_DIR}/builds/plugin${bitappendix}")
message(${disttarget})
function(add_library_and_link_target TARGET_NAME)
    add_library(${TARGET_NAME} MODULE ${ARGN} ../extensionimpl.cpp)
    target_precompile_headers(${TARGET_NAME} REUSE_FROM extpch)
    target_link_libraries(${TARGET_NAME} PRIVATE extpch shell32 winhttp Qt5::Widgets Qt5::WebSockets)
    set_target_properties(${TARGET_NAME} PROPERTIES 
        LIBRARY_OUTPUT_DIRECTORY ${disttarget}
        LIBRARY_OUTPUT_DIRECTORY_DEBUG ${disttarget}
        LIBRARY_OUTPUT_DIRECTORY_RELEASE ${disttarget}
    )
        
    
endfunction()

# Newer version of CMake does not allow spaces in target names (even if escaped with "\ ")
add_library_and_link_target(BingTranslate bingtranslate.cpp translatewrapper.cpp network.cpp)
add_library_and_link_target(CopytoClipboard copyclipboard.cpp)
add_library_and_link_target(DeepLTranslate deepltranslate.cpp translatewrapper.cpp network.cpp)


add_library_and_link_target(DevToolsDeepLTranslate devtoolsdeepltranslate.cpp devtools.cpp translatewrapper.cpp network.cpp)
add_library_and_link_target(DevToolsPapagoTranslate devtoolspapagotranslate.cpp devtools.cpp translatewrapper.cpp network.cpp)
add_library_and_link_target(DevToolsSystranTranslate devtoolssystrantranslate.cpp devtools.cpp translatewrapper.cpp network.cpp)
add_library_and_link_target(ExtraNewlines extranewlines.cpp)
add_library_and_link_target(ExtraWindow extrawindow.cpp)
add_library_and_link_target(GoogleTranslate googletranslate.cpp translatewrapper.cpp network.cpp)
add_library_and_link_target(RegexFilter regexfilter.cpp)
add_library_and_link_target(RegexReplacer regexreplacer.cpp)
add_library_and_link_target(RemoveRepeatedCharacters removerepeatchar.cpp)
add_library_and_link_target(RemoveRepeatedPhrases removerepeatphrase.cpp)
add_library_and_link_target(RemoveRepeatedPhrases2 removerepeatphrase2.cpp)
add_library_and_link_target(Remove30RepeatedSentences removerepeatsentence.cpp)
add_library_and_link_target(Replacer replacer.cpp)
add_library_and_link_target(Styler styler.cpp)
add_library_and_link_target(ThreadLinker threadlinker.cpp)



if (NOT EXISTS ${disttarget}/Qt5WebSockets.dll AND NOT EXISTS ${disttarget}/Qt5WebSocketsd.dll)
add_custom_command(TARGET DevToolsDeepLTranslate
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E remove_directory "${CMAKE_CURRENT_BINARY_DIR}/windeployqt"
    COMMAND set PATH=%PATH%$<SEMICOLON>${qt5_install_prefix}/bin
    COMMAND Qt5::windeployqt --dir ${disttarget} "${disttarget}/DevToolsDeepLTranslate.dll"  --release
)
endif()
