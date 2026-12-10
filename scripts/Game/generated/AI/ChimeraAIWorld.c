/*
===========================================
Do not modify, this script is generated
===========================================
*/

/*!
\addtogroup AI
\{
*/

class ChimeraAIWorldClass: AIWorldClass
{
}

class ChimeraAIWorld: AIWorld
{
	// dispatcher re-checks HasObserverInRange before spawning.
	proto external void EnqueueSpawnRequest(AIGroup group, int slotsWanted, float observerRange = 0);
	// despawned so stale partial-fill requests do not re-materialise it on the next tick.
	proto external void PurgeSpawnRequestsForGroup(AIGroup group);
	// Diagnostic read-only: number of evictions performed in the last ProcessSpawnQueue pass.
	proto external int GetLastTickEvictions();
	// Runtime override for one-by-one spawning. When false, one queue dispatch spawns the whole group.
	proto external void SetPartialFillEnabled(bool enabled);
	// When false, SCR_AIGroup.RequestSpawn requests all live slots on first activation.
	proto external bool IsPartialFillEnabled();
	// World dormancy switch (AIWorld prefab or -disableAIDormancy). False = no distance despawn.
	proto external bool IsGroupDormancyEnabled();
	proto external int GetCurrentAmountOfLimitedAIsForFaction(FactionKey factionKey);
	// Obsolete: per-faction AI limits were removed. Always returns -1 (no limit defined). Kept for script compatibility.
	proto external int GetAILimitForFaction(FactionKey factionKey);
	// Obsolete: per-faction AI limits were removed. Always returns true. Kept for script compatibility.
	proto external bool CanLimitedAIBeAddedForFaction(FactionKey factionKey);
	proto external void RequestRoadNetworkRebuild(vector min, vector max);
	// get road network
	proto external RoadNetworkManager GetRoadNetworkManager();
}

/*!
\}
*/
