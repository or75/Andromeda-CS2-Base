#include "Hook_NetworkMessages.hpp"

#include <CS2/SDK/SDK.hpp>
#include <CS2/SDK/Interface/CSoundOpSystem.hpp>
#include <CS2/SDK/Network/CNetworkMessages.hpp>
#include <CS2/SDK/Math/Vector3.hpp>
#include <CS2/SDK/Update/Offsets.hpp>

#include <CS2/Protobuf/gameevents.pb.h>

auto Hook_CNetworkMessages_Serialize( CNetworkMessages* pCNetworkMessages , void* NetMessageHandle_t , CNetMessagePB* pCNetMessagePB ) -> bool
{
	CNetMessagePB* pNetProtoMessage = reinterpret_cast<CNetMessagePB*>( (PBYTE)pCNetMessagePB + g_ProtobufMsgOffset );
	{
		const auto& MessageName = pNetProtoMessage->GetDescriptor()->name();

		//if ( MessageName != "CNETMsg_Tick" && MessageName != "CSVCMsg_PacketEntities" && MessageName != "CCLCMsg_Move" )
		//	DEV_LOG( "Hook_CNetworkMessages_Serialize: %s\n" , MessageName.c_str() );

		if ( MessageName == "CMsgSosStartSoundEvent" )
		{
			CMsgSosStartSoundEvent* pMessage = reinterpret_cast<CMsgSosStartSoundEvent*>( pNetProtoMessage );
			{
				std::string SoundName = "null";
				Vector3 SoundPos;
				auto SourceEntityIndex = 0;

				if ( pMessage->has_source_entity_index() )
					SourceEntityIndex = pMessage->source_entity_index();

				if ( pMessage->has_packed_params() && pMessage->packed_params().size() >= 19 && pMessage->packed_params().data() )
					SoundPos = *(Vector3*)( pMessage->packed_params().data() + 7 );

				const char* szSoundEventName = SDK::Interfaces::SoundOpSystem()->GetCSoundEventManager()->GetSoundEventName( pMessage->soundevent_hash() );

				if ( szSoundEventName )
					SoundName = szSoundEventName;

				DEV_LOG( "StartSoundEvent: %i , %s\n" , SourceEntityIndex , SoundName.c_str() );
			}
		}
	}

	return CNetworkMessages_Serialize_o( pCNetworkMessages , NetMessageHandle_t , pCNetMessagePB );
}
