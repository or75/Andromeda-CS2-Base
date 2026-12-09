#pragma once

#include <Common/Common.hpp>

class CNetMessagePB;
class CNetworkMessages;

auto Hook_CNetworkMessages_Serialize( CNetworkMessages* pCNetworkMessages , void* NetMessageHandle_t , CNetMessagePB* pCNetMessagePB ) -> bool;

using CNetworkMessages_Serialize_t = decltype( &Hook_CNetworkMessages_Serialize );
inline CNetworkMessages_Serialize_t CNetworkMessages_Serialize_o = nullptr;
