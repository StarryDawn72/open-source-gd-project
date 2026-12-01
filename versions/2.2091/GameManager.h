#pragma once

#define GM GameManager::sharedState()
#define PL GameManager::sharedState()->getPlayLayer()
#define EL GameManager::sharedState()->getEditorLayer()
#define GL GameManager::sharedState()->getGameLayer()

#define kGVDisableHighObjectAlert "0082"
#define kGVDisableSongAlert "0083"
#define kGVShownCoinDisclaimer "0063"
#define kGVCheckIfServerOnline "0055"
#define kGVStaticTraceArrows "0181"
#define kGVHideInvisible "0121"
#define kGVEditorLDM "0209"
#define kGVRandomOption001 "0095"

// TODO: make class