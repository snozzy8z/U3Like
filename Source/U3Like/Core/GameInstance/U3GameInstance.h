// U3Like Game - Game Instance
#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "U3GameInstance.generated.h"

/**
 * Base Game Instance for U3Like
 */
UCLASS()
class U3LIKE_API UU3GameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UU3GameInstance();

	virtual void Init() override;
	virtual void Shutdown() override;

	// Session management
	UPROPERTY(BlueprintReadWrite, Category = "Session")
	FString SessionName;

	UPROPERTY(BlueprintReadWrite, Category = "Session")
	int32 MaxSessionPlayers;

	UPROPERTY(BlueprintReadWrite, Category = "Session")
	bool bIsSessionActive;

	// Server information
	UPROPERTY(BlueprintReadWrite, Category = "Server")
	FString ServerName;

	UPROPERTY(BlueprintReadWrite, Category = "Server")
	int32 ServerPort;

	UPROPERTY(BlueprintReadWrite, Category = "Server")
	bool bIsServer;

	UPROPERTY(BlueprintReadWrite, Category = "Server")
	bool bIsListenServer;

	// Player information
	UPROPERTY(BlueprintReadWrite, Category = "Player")
	FString PlayerNickname;

	UPROPERTY(BlueprintReadWrite, Category = "Player")
	int32 PlayerTeamID;

	// Session creation and joining
	UFUNCTION(BlueprintCallable, Category = "Session")
	void CreateSession(const FString& InSessionName, int32 InMaxPlayers, bool bIsLAN);

	UFUNCTION(BlueprintCallable, Category = "Session")
	void FindSessions();

	UFUNCTION(BlueprintCallable, Category = "Session")
	void JoinSession(const FString& InSessionName);

	UFUNCTION(BlueprintCallable, Category = "Session")
	void DestroySession();

	// Travel and loading
	UFUNCTION(BlueprintCallable, Category = "Travel")
	void TravelToMap(const FString& MapName, bool bAbsolute = true);

	UFUNCTION(BlueprintCallable, Category = "Travel")
	void LoadLevel(const FString& LevelName);

	// Utility
	UFUNCTION(BlueprintCallable, Category = "Utility")
	void SetPlayerNickname(const FString& InNickname);

	UFUNCTION(BlueprintPure, Category = "Utility")
	FString GetGameVersion() const { return TEXT("1.0.0"); }

	// Session events
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Session")
	void OnSessionCreated(bool bSuccess);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Session")
	void OnSessionJoined(bool bSuccess);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Session")
	void OnSessionDestroyed();
};
