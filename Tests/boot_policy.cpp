#include "../WhateverGreen/kern_boot_policy.hpp"

using WegBootPolicy::skipInit;

static_assert(!skipInit(true, 0));
static_assert(!skipInit(true, LiluAPI::RunningNormal));
static_assert(!skipInit(true, LiluAPI::RunningSafeMode));
static_assert(!skipInit(true, LiluAPI::RunningNormal | LiluAPI::RunningSafeMode));
static_assert(skipInit(true, LiluAPI::RunningInstallerRecovery));
static_assert(skipInit(true, LiluAPI::RunningInstallerRecovery | LiluAPI::RunningSafeMode));
static_assert(skipInit(true, LiluAPI::RunningNormal | LiluAPI::RunningInstallerRecovery));
static_assert(skipInit(true, LiluAPI::RunningNormal | LiluAPI::RunningInstallerRecovery | LiluAPI::RunningSafeMode));
static_assert(!skipInit(false, LiluAPI::RunningInstallerRecovery));
static_assert(!skipInit(false, LiluAPI::RunningNormal));
static_assert(!skipInit(false, LiluAPI::RunningSafeMode));
static_assert(!skipInit(false, LiluAPI::RunningInstallerRecovery | LiluAPI::RunningSafeMode));
