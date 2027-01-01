// main.dol 0x800215D0-0x8002169C: the pointers to the game's notice texts, which the
// main.dol units and the game modules read. The unit has no code besides the prefix
// statics' initializer. The texts themselves are arrays in disc_system_data.inc: the
// fan translation rewrote some of them in place, and that unit holds the whole block.
// Names are placeholders.
#include "types.h"

extern "C" {
extern const char gTxtNoArrow[];
extern const char gTxtLeftArrow[];
extern const char gTxtRightArrow[];
extern const char gTxtOptionOn[];
extern const char gTxtOptionOff[];
extern const char gTxtSettingsSet[];
extern const char gTxtOptionRemember[];
extern const char gTxtOptionReset[];
extern const char gTxtArrowGap[];
extern const char gTxtDiscCoverOpen[];
extern const char gTxtInsertGameDisc[];
extern const char gTxtDiscReadError[];
extern const char gTxtDiscFatalError[];
extern const char gTxtPleaseWait[];
extern const char gTxtNoMemoryCard[];
extern const char gTxtNoMemoryCardWarning[];
extern const char gTxtMemoryCardFull[];
extern const char gTxtNameNotSavedNoCard[];
extern const char gTxtAskFormatCard[];
extern const char gTxtMemoryCardNeedsFormat[];
extern const char gTxtConfirmFormatCard[];
extern const char gTxtFormatFailed[];
extern const char gTxtFormatDone[];
extern const char gTxtMemoryCardBroken[];
extern const char gTxtPlayingWithoutSave[];
extern const char gTxtSaveDataMissingCantSave[];
extern const char gTxtSaveDataMissingCantLoad[];
extern const char gTxtNotAMemoryCard[];
extern const char gTxtMemoryCardSaveFailed[];
extern const char gTxtMemoryCardLoadFailed[];
extern const char gTxtSaving[];
extern const char gTxtAdventureSaved[];
extern const char gTxtSaveVersionDiffers[];
extern const char gTxtSaveDamaged[];
extern const char gTxtRepairingSaveRecord[];
extern const char gTxtStartsInFormat[];
extern const char gTxtEndsInFormat[];
extern const char gTxtAskConnectNetwork[];
extern const char gTxtConnectingNetwork[];
extern const char gTxtTestingNetwork[];
extern const char gTxtConnectingGameServer[];
extern const char gTxtConnectingMatchServer[];
extern const char gTxtAccessingMatchServer[];
extern const char gTxtDisconnectingNetwork[];
extern const char gTxtEnterProviderPassword[];
extern const char gTxtEnterServerIp[];
extern const char gTxtAskStopConnecting[];
extern const char gTxtVisitedWorldEnded[];
extern const char gTxtVisitedWorldGone[];
extern const char gTxtChosenWorldGone[];
extern const char gTxtWorldSuspended[];
extern const char gTxtAskWaitForWorld[];
extern const char gTxtAskRumbleWhenFound[];
extern const char gTxtWaitingForWorld[];
extern const char gTxtRewardsHeader[];
extern const char gTxtRewardClearPoints[];
extern const char gTxtRewardMascotRecipe[];
extern const char gTxtRewardAccessory[];
extern const char gTxtNoHistory[];
extern const char gTxtShutdownCancelled[];
extern const char gTxtMenuSave[];
extern const char gTxtMenuQuit[];
extern const char gTxtMenuFinish[];
extern const char gTxtMenuStart[];
extern const char gTxtMenuLogOut[];
extern const char gTxtMenuHistory[];
extern const char gTxtMenuSettings[];
extern const char gTxtMenuKick[];
extern const char gTxtAskSave[];
extern const char gTxtAskSaveTwoPlayers[];
extern const char gTxtAskSaveAndExit[];
extern const char gTxtAskQuitUnsaved[];
extern const char gTxtCannotQuitHere[];
extern const char gTxtAskSaveAndGoHome[];
extern const char gTxtAskSaveAndGoHomeTwoPlayers[];
extern const char gTxtAskReturnToRoom[];
extern const char gTxtNoSaveNearMonsters[];
extern const char gTxtTeleSendFailed[];
extern const char gTxtCantCarryMore[];
extern const char gTxtItemCantBeSent[];
extern const char gTxtCantSendToAbsent[];
extern const char gTxtNobodyThere[];
extern const char gTxtSpellNameSuffix[];
extern const char gTxtItWasItem[];
}

extern const char* const gMsgNoArrow = gTxtNoArrow;
extern const char* const gMsgLeftArrow = gTxtLeftArrow;
extern const char* const gMsgRightArrow = gTxtRightArrow;
extern const char* const gMsgOptionOn = gTxtOptionOn;
extern const char* const gMsgOptionOff = gTxtOptionOff;
extern const char* const gMsgSettingsSet = gTxtSettingsSet;
extern const char* const gMsgOptionRemember = gTxtOptionRemember;
extern const char* const gMsgOptionReset = gTxtOptionReset;
extern const char* const gMsgArrowGap = gTxtArrowGap;
extern const char* const gMsgDiscCoverOpen = gTxtDiscCoverOpen;
extern const char* const gMsgInsertGameDisc = gTxtInsertGameDisc;
extern const char* const gMsgDiscReadError = gTxtDiscReadError;
extern const char* const gMsgDiscFatalError = gTxtDiscFatalError;
extern const char* const gMsgPleaseWait = gTxtPleaseWait;  // "Please wait..."
extern const char* const gMsgNoMemoryCard = gTxtNoMemoryCard;
extern const char* const gMsgNoMemoryCardWarning = gTxtNoMemoryCardWarning;
extern const char* const gMsgMemoryCardFull = gTxtMemoryCardFull;
extern const char* const gMsgNameNotSavedNoCard = gTxtNameNotSavedNoCard;
extern const char* const gMsgAskFormatCard = gTxtAskFormatCard;
extern const char* const gMsgMemoryCardNeedsFormat = gTxtMemoryCardNeedsFormat;
extern const char* const gMsgConfirmFormatCard = gTxtConfirmFormatCard;
extern const char* const gMsgFormatFailed = gTxtFormatFailed;
extern const char* const gMsgFormatDone = gTxtFormatDone;
extern const char* const gMsgMemoryCardBroken = gTxtMemoryCardBroken;
extern const char* const gMsgPlayingWithoutSave = gTxtPlayingWithoutSave;
extern const char* const gMsgSaveDataMissingCantSave = gTxtSaveDataMissingCantSave;
extern const char* const gMsgSaveDataMissingCantLoad = gTxtSaveDataMissingCantLoad;
extern const char* const gMsgNotAMemoryCard = gTxtNotAMemoryCard;
extern const char* const gMsgMemoryCardSaveFailed = gTxtMemoryCardSaveFailed;
extern const char* const gMsgMemoryCardLoadFailed = gTxtMemoryCardLoadFailed;
extern const char* const gMsgSaving = gTxtSaving;
extern const char* const gMsgAdventureSaved = gTxtAdventureSaved;  // "Adventure has been saved."
extern const char* const gMsgSaveVersionDiffers = gTxtSaveVersionDiffers;
extern const char* const gMsgSaveDamaged = gTxtSaveDamaged;
extern const char* const gMsgRepairingSaveRecord = gTxtRepairingSaveRecord;
extern const char* const gMsgStartsInFormat = gTxtStartsInFormat;
extern const char* const gMsgEndsInFormat = gTxtEndsInFormat;
extern const char* const gMsgAskConnectNetwork = gTxtAskConnectNetwork;
extern const char* const gMsgConnectingNetwork = gTxtConnectingNetwork;
extern const char* const gMsgTestingNetwork = gTxtTestingNetwork;
extern const char* const gMsgConnectingGameServer = gTxtConnectingGameServer;
extern const char* const gMsgConnectingMatchServer = gTxtConnectingMatchServer;
extern const char* const gMsgAccessingMatchServer = gTxtAccessingMatchServer;
extern const char* const gMsgDisconnectingNetwork = gTxtDisconnectingNetwork;
extern const char* const gMsgEnterProviderPassword = gTxtEnterProviderPassword;
extern const int kPasswordTries = 5;
extern const char* const gMsgEnterServerIp = gTxtEnterServerIp;
extern const char* const gMsgAskStopConnecting = gTxtAskStopConnecting;
extern const char* const gMsgVisitedWorldEnded = gTxtVisitedWorldEnded;
extern const char* const gMsgVisitedWorldGone = gTxtVisitedWorldGone;
extern const char* const gMsgChosenWorldGone = gTxtChosenWorldGone;
extern const char* const gMsgWorldSuspended = gTxtWorldSuspended;
extern const char* const gMsgAskWaitForWorld = gTxtAskWaitForWorld;
extern const char* const gMsgAskRumbleWhenFound = gTxtAskRumbleWhenFound;
extern const char* const gMsgWaitingForWorld = gTxtWaitingForWorld;
extern const char* const gMsgRewardsHeader = gTxtRewardsHeader;
extern const char* const gMsgRewardClearPoints = gTxtRewardClearPoints;
extern const char* const gMsgRewardMascotRecipe = gTxtRewardMascotRecipe;
extern const char* const gMsgRewardAccessory = gTxtRewardAccessory;
extern const char* const gMsgNoHistory = gTxtNoHistory;
extern const char* const gMsgShutdownCancelled = gTxtShutdownCancelled;
extern const char* const gMsgMenuSave = gTxtMenuSave;
extern const char* const gMsgMenuQuit = gTxtMenuQuit;  // "Quit"
extern const char* const gMsgMenuFinish = gTxtMenuFinish;
extern const char* const gMsgMenuStart = gTxtMenuStart;
extern const char* const gMsgMenuLogOut = gTxtMenuLogOut;
extern const char* const gMsgMenuHistory = gTxtMenuHistory;  // "History"
extern const char* const gMsgMenuSettings = gTxtMenuSettings;  // "Settings"
extern const char* const gMsgMenuKick = gTxtMenuKick;
extern const char* const gMsgAskSave = gTxtAskSave;  // "Save adventure to memory card?"
extern const char* const gMsgAskSaveTwoPlayers = gTxtAskSaveTwoPlayers;
extern const char* const gMsgAskSaveAndExit = gTxtAskSaveAndExit;  // "Save and exit to the Main Menu?"
extern const char* const gMsgAskQuitUnsaved = gTxtAskQuitUnsaved;
extern const char* const gMsgCannotQuitHere = gTxtCannotQuitHere;
extern const char* const gMsgAskSaveAndGoHome = gTxtAskSaveAndGoHome;  // "Would you like to save and return home?"
extern const char* const gMsgAskSaveAndGoHomeTwoPlayers = gTxtAskSaveAndGoHomeTwoPlayers;
extern const char* const gMsgAskReturnToRoom = gTxtAskReturnToRoom;
extern const char* const gMsgNoSaveNearMonsters = gTxtNoSaveNearMonsters;
extern const char* const gMsgTeleSendFailed = gTxtTeleSendFailed;
extern const char* const gMsgCantCarryMore = gTxtCantCarryMore;
extern const char* const gMsgItemCantBeSent = gTxtItemCantBeSent;
extern const char* const gMsgCantSendToAbsent = gTxtCantSendToAbsent;
extern const char* const gMsgNobodyThere = gTxtNobodyThere;
extern const char* const gMsgSpellNameSuffix = gTxtSpellNameSuffix;
extern const char* const gMsgItWasItem = gTxtItWasItem;
