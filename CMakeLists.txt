cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(cocos2dx VERSION 2.0.1)

set(COCOS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/cocos2dx)
set(EXT_DIR ${COCOS_DIR}/extensions)

add_compile_definitions(COCOS2D_DEBUG=1)
set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -g)

set(COCOS_SRC
  ${COCOS_DIR}/CCConfiguration.cpp
  ${COCOS_DIR}/CCDrawingPrimitives.cpp
  ${COCOS_DIR}/CCScheduler.cpp
  ${COCOS_DIR}/CCCamera.cpp
  ${COCOS_DIR}/cocos2d.cpp
  ${COCOS_DIR}/CCDirector.cpp

  ${COCOS_DIR}/actions/CCAction.cpp
  ${COCOS_DIR}/actions/CCActionCamera.cpp
  ${COCOS_DIR}/actions/CCActionCatmullRom.cpp
  ${COCOS_DIR}/actions/CCActionEase.cpp
  ${COCOS_DIR}/actions/CCActionGrid.cpp
  ${COCOS_DIR}/actions/CCActionGrid3D.cpp
  ${COCOS_DIR}/actions/CCActionInstant.cpp
  ${COCOS_DIR}/actions/CCActionInterval.cpp
  ${COCOS_DIR}/actions/CCActionManager.cpp
  ${COCOS_DIR}/actions/CCActionPageTurn3D.cpp
  ${COCOS_DIR}/actions/CCActionProgressTimer.cpp
  ${COCOS_DIR}/actions/CCActionTiledGrid.cpp
  ${COCOS_DIR}/actions/CCActionTween.cpp

  ${COCOS_DIR}/base_nodes/CCAtlasNode.cpp
  ${COCOS_DIR}/base_nodes/CCNode.cpp

  ${COCOS_DIR}/effects/CCGrabber.cpp
  ${COCOS_DIR}/effects/CCGrid.cpp

  ${COCOS_DIR}/cocoa/CCAffineTransform.cpp
  ${COCOS_DIR}/cocoa/CCGeometry.cpp
  ${COCOS_DIR}/cocoa/CCAutoreleasePool.cpp
  ${COCOS_DIR}/cocoa/CCDictionary.cpp
  ${COCOS_DIR}/cocoa/CCNS.cpp
  ${COCOS_DIR}/cocoa/CCObject.cpp
  ${COCOS_DIR}/cocoa/CCSet.cpp
  ${COCOS_DIR}/cocoa/CCString.cpp
  ${COCOS_DIR}/cocoa/CCZone.cpp
  ${COCOS_DIR}/cocoa/CCArray.cpp

  ${COCOS_DIR}/label_nodes/CCLabelAtlas.cpp
  ${COCOS_DIR}/label_nodes/CCLabelBMFont.cpp
  ${COCOS_DIR}/label_nodes/CCLabelTTF.cpp

  ${COCOS_DIR}/layers_scenes_transitions_nodes/CCLayer.cpp
  ${COCOS_DIR}/layers_scenes_transitions_nodes/CCScene.cpp
  ${COCOS_DIR}/layers_scenes_transitions_nodes/CCTransition.cpp
  ${COCOS_DIR}/layers_scenes_transitions_nodes/CCTransitionPageTurn.cpp
  ${COCOS_DIR}/layers_scenes_transitions_nodes/CCTransitionProgress.cpp

  ${COCOS_DIR}/menu_nodes/CCMenu.cpp
  ${COCOS_DIR}/menu_nodes/CCMenuItem.cpp

  ${COCOS_DIR}/misc_nodes/CCMotionStreak.cpp
  ${COCOS_DIR}/misc_nodes/CCProgressTimer.cpp
  ${COCOS_DIR}/misc_nodes/CCRenderTexture.cpp

  ${COCOS_DIR}/shaders/ccShaders.cpp
  ${COCOS_DIR}/shaders/CCGLProgram.cpp
  ${COCOS_DIR}/shaders/ccGLStateCache.cpp
  ${COCOS_DIR}/shaders/CCShaderCache.cpp

  ${COCOS_DIR}/sprite_nodes/CCAnimation.cpp
  ${COCOS_DIR}/sprite_nodes/CCAnimationCache.cpp
  ${COCOS_DIR}/sprite_nodes/CCSprite.cpp
  ${COCOS_DIR}/sprite_nodes/CCSpriteBatchNode.cpp
  ${COCOS_DIR}/sprite_nodes/CCSpriteFrame.cpp
  ${COCOS_DIR}/sprite_nodes/CCSpriteFrameCache.cpp

  ${COCOS_DIR}/support/CCProfiling.cpp
  ${COCOS_DIR}/support/CCPointExtension.cpp
  ${COCOS_DIR}/support/TransformUtils.cpp
  ${COCOS_DIR}/support/CCUserDefault.cpp
  ${COCOS_DIR}/support/base64.cpp
  ${COCOS_DIR}/support/ccUtils.cpp
  ${COCOS_DIR}/support/CCVertex.cpp
  ${COCOS_DIR}/support/data_support/ccCArray.cpp
  ${COCOS_DIR}/support/image_support/TGAlib.cpp
  ${COCOS_DIR}/support/zip_support/ZipUtils.cpp
  ${COCOS_DIR}/support/zip_support/ioapi.cpp
  ${COCOS_DIR}/support/zip_support/unzip.cpp

  ${COCOS_DIR}/textures/CCTexture2D.cpp
  ${COCOS_DIR}/textures/CCTextureAtlas.cpp
  ${COCOS_DIR}/textures/CCTextureCache.cpp
  ${COCOS_DIR}/textures/CCTexturePVR.cpp

  ${COCOS_DIR}/kazmath/src/aabb.c
  ${COCOS_DIR}/kazmath/src/mat3.c
  ${COCOS_DIR}/kazmath/src/mat4.c
  ${COCOS_DIR}/kazmath/src/plane.c
  ${COCOS_DIR}/kazmath/src/quaternion.c
  ${COCOS_DIR}/kazmath/src/ray2.c
  ${COCOS_DIR}/kazmath/src/utility.c
  ${COCOS_DIR}/kazmath/src/vec2.c
  ${COCOS_DIR}/kazmath/src/vec3.c
  ${COCOS_DIR}/kazmath/src/vec4.c
  ${COCOS_DIR}/kazmath/src/GL/mat4stack.c
  ${COCOS_DIR}/kazmath/src/GL/matrix.c

  ${COCOS_DIR}/platform/third_party/linux/glad/src/glad.c
  ${COCOS_DIR}/platform/linux/CCApplication.cpp
  ${COCOS_DIR}/platform/linux/CCEGLView.cpp
  ${COCOS_DIR}/platform/linux/CCImage.cpp
  ${COCOS_DIR}/platform/linux/CCFileUtils.cpp
  ${COCOS_DIR}/platform/linux/CCCommon.cpp

  ${COCOS_DIR}/platform/CCEGLViewProtocol.cpp
  ${COCOS_DIR}/platform/CCSAXParser.cpp
  ${COCOS_DIR}/platform/CCThread.cpp
  ${COCOS_DIR}/platform/platform.cpp

  ${COCOS_DIR}/touch_dispatcher/CCTouchDispatcher.cpp
  ${COCOS_DIR}/touch_dispatcher/CCTouchHandler.cpp

  ${COCOS_DIR}/tileMap_parallax_nodes/CCParallaxNode.cpp
  ${COCOS_DIR}/tileMap_parallax_nodes/CCTMXLayer.cpp
  ${COCOS_DIR}/tileMap_parallax_nodes/CCTMXObjectGroup.cpp
  ${COCOS_DIR}/tileMap_parallax_nodes/CCTMXTiledMap.cpp
  ${COCOS_DIR}/tileMap_parallax_nodes/CCTMXXMLParser.cpp
  ${COCOS_DIR}/tileMap_parallax_nodes/CCTileMapAtlas.cpp

  ${COCOS_DIR}/keypad_dispatcher/CCKeypadDispatcher.cpp
  ${COCOS_DIR}/keypad_dispatcher/CCKeypadDelegate.cpp

  ${COCOS_DIR}/particle_nodes/CCParticleExamples.cpp
  ${COCOS_DIR}/particle_nodes/CCParticleSystem.cpp
  ${COCOS_DIR}/particle_nodes/CCParticleBatchNode.cpp
  ${COCOS_DIR}/particle_nodes/CCParticleSystemQuad.cpp

  ${COCOS_DIR}/text_input_node/CCIMEDispatcher.cpp
  ${COCOS_DIR}/text_input_node/CCTextFieldTTF.cpp

  ${COCOS_DIR}/script_support/CCScriptSupport.cpp
)

set(COCOS_INC
  ${COCOS_DIR}
  ${COCOS_DIR}/kazmath/include
  ${COCOS_DIR}/platform
  ${COCOS_DIR}/platform/linux
  ${COCOS_DIR}/platform/third_party/linux/glad/include
  ${COCOS_DIR}/include)

set(EXT_SRC
  ${EXT_DIR}/CCNotificationCenter/CCNotificationCenter.cpp

  ${EXT_DIR}/CCTextureWatcher/CCTextureWatcher.cpp

  ${EXT_DIR}/CCListView/CCListView.cpp
  ${EXT_DIR}/CCListView/CCListViewCell.cpp

  ${EXT_DIR}/CCBReader/CCBFileLoader.cpp
  ${EXT_DIR}/CCBReader/CCNodeLoaderLibrary.cpp
  ${EXT_DIR}/CCBReader/CCNodeLoader.cpp
  ${EXT_DIR}/CCBReader/CCBReader.cpp
  ${EXT_DIR}/CCBReader/CCControlButtonLoader.cpp
  ${EXT_DIR}/CCBReader/CCControlLoader.cpp
  ${EXT_DIR}/CCBReader/CCLabelBMFontLoader.cpp
  ${EXT_DIR}/CCBReader/CCLabelTTFLoader.cpp
  ${EXT_DIR}/CCBReader/CCLayerLoader.cpp
  ${EXT_DIR}/CCBReader/CCLayerColorLoader.cpp
  ${EXT_DIR}/CCBReader/CCLayerGradientLoader.cpp
  ${EXT_DIR}/CCBReader/CCMenuItemLoader.cpp
  ${EXT_DIR}/CCBReader/CCMenuItemImageLoader.cpp
  ${EXT_DIR}/CCBReader/CCSpriteLoader.cpp
  ${EXT_DIR}/CCBReader/CCScale9SpriteLoader.cpp
  ${EXT_DIR}/CCBReader/CCScrollViewLoader.cpp
  ${EXT_DIR}/CCBReader/CCParticleSystemQuadLoader.cpp

  ${EXT_DIR}/CCNotificationCenter/CCNotificationCenter.cpp

  ${EXT_DIR}/CCControlExtension/CCControl.cpp
  ${EXT_DIR}/CCControlExtension/CCControlButton.cpp
  ${EXT_DIR}/CCControlExtension/CCScale9Sprite.cpp
  ${EXT_DIR}/CCControlExtension/CCSpacer.cpp
  ${EXT_DIR}/CCControlExtension/CCMenuPassive.cpp
  ${EXT_DIR}/CCControlExtension/CCInvocation.cpp
  ${EXT_DIR}/CCControlExtension/CCControlUtils.cpp
  ${EXT_DIR}/CCControlExtension/CCControlSwitch.cpp
  ${EXT_DIR}/CCControlExtension/CCControlSlider.cpp
  ${EXT_DIR}/CCControlExtension/CCControlSaturationBrightnessPicker.cpp
  ${EXT_DIR}/CCControlExtension/CCControlHuePicker.cpp
  ${EXT_DIR}/CCControlExtension/CCControlColourPicker.cpp

  ${EXT_DIR}/CCScrollView/CCScrollView.cpp
)

find_package(LibXml2 REQUIRED)
find_package(glfw3 REQUIRED)
find_package(PNG REQUIRED)
find_package(JPEG REQUIRED)
find_package(TIFF REQUIRED)
find_package(Freetype REQUIRED)
find_package(Fontconfig)
add_library(cocos2dx SHARED ${COCOS_SRC} ${EXT_SRC})
target_include_directories(cocos2dx PUBLIC ${COCOS_INC})

target_link_libraries(cocos2dx PUBLIC LibXml2::LibXml2 PNG::PNG JPEG::JPEG TIFF::TIFF Freetype::Freetype Fontconfig::Fontconfig glfw)
