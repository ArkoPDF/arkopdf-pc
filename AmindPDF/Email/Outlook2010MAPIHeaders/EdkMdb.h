









#ifndef EDKMDB_INCLUDED
#define EDKMDB_INCLUDED







#define pidStoreNonTransMin				0x0E40
#define pidExchangeXmitReservedMin		0x3FE0
#define pidExchangeNonXmitReservedMin	0x65E0
#define pidProfileMin					0x6600
#define pidStoreMin						0x6618
#define pidFolderMin					0x6638
#define pidMessageReadOnlyMin			0x6640
#define pidMessageWriteableMin			0x6658
#define pidAttachReadOnlyMin			0x666C
#define pidSpecialMin					0x6670
#define pidAdminMin						0x6690
#define pidSecureProfileMin				PROP_ID_SECURE_MIN
#define pidRenMsgFldMin					0x1080
#define pidLocalStoreInternalMin		0x6500		
#define pidLocalStoreInternalMax		0x65C0

















#define pbGlobalProfileSectionGuid	"\x13\xDB\xB0\xC8\xAA\x05\x10\x1A\x9B\xB0\x00\xAA\x00\x2F\xC4\x5A"




#define PR_PROFILE_VERSION				PROP_TAG( PT_LONG, pidProfileMin+0x00)
#define PR_PROFILE_CONFIG_FLAGS			PROP_TAG( PT_LONG, pidProfileMin+0x01)
#define PR_PROFILE_HOME_SERVER			PROP_TAG( PT_STRING8, pidProfileMin+0x02)
#define PR_PROFILE_HOME_SERVER_DN		PROP_TAG( PT_STRING8, pidProfileMin+0x12)
#define PR_PROFILE_HOME_SERVER_ADDRS	PROP_TAG( PT_MV_STRING8, pidProfileMin+0x13)
#define PR_PROFILE_USER					PROP_TAG( PT_STRING8, pidProfileMin+0x03)
#define PR_PROFILE_CONNECT_FLAGS		PROP_TAG( PT_LONG, pidProfileMin+0x04)
#define PR_PROFILE_TRANSPORT_FLAGS		PROP_TAG( PT_LONG, pidProfileMin+0x05)
#define PR_PROFILE_UI_STATE				PROP_TAG( PT_LONG, pidProfileMin+0x06)
#define PR_PROFILE_UNRESOLVED_NAME		PROP_TAG( PT_STRING8, pidProfileMin+0x07)
#define PR_PROFILE_UNRESOLVED_SERVER	PROP_TAG( PT_STRING8, pidProfileMin+0x08)
#define PR_PROFILE_BINDING_ORDER		PROP_TAG( PT_STRING8, pidProfileMin+0x09)
#define PR_PROFILE_MAX_RESTRICT			PROP_TAG( PT_LONG, pidProfileMin+0x0D)
#define PR_PROFILE_AB_FILES_PATH		PROP_TAG( PT_STRING8, pidProfileMin+0xE)
#define PR_PROFILE_OFFLINE_STORE_PATH	PROP_TAG( PT_STRING8, pidProfileMin+0x10)
#define PR_PROFILE_OFFLINE_INFO			PROP_TAG( PT_BINARY, pidProfileMin+0x11)
#define PR_PROFILE_ADDR_INFO			PROP_TAG( PT_BINARY, pidSpecialMin+0x17)
#define PR_PROFILE_OPTIONS_DATA			PROP_TAG( PT_BINARY, pidSpecialMin+0x19)
#define PR_PROFILE_SECURE_MAILBOX		PROP_TAG( PT_BINARY, pidSecureProfileMin + 0)
#define PR_DISABLE_WINSOCK				PROP_TAG( PT_LONG, pidProfileMin+0x18)
#define PR_PROFILE_AUTH_PACKAGE			PROP_TAG( PT_LONG, pidProfileMin+0x19)	
#define PR_PROFILE_RECONNECT_INTERVAL	PROP_TAG( PT_LONG, pidProfileMin+0x1a)	
#define PR_PROFILE_SERVER_VERSION		PROP_TAG( PT_LONG, pidProfileMin+0x1b)



#define PR_PROFILE_ABP_ALLOW_RECONNECT		PROP_TAG( PT_LONG, pidProfileMin+0x39)
#define PR_PROFILE_ABP_MTHREAD_TIMEOUT_SECS	PROP_TAG( PT_LONG, pidProfileMin+0x3A)


#define PR_OST_ENCRYPTION				PROP_TAG(PT_LONG, 0x6702)


#define OSTF_NO_ENCRYPTION				((DWORD)0x80000000)
#define OSTF_COMPRESSABLE_ENCRYPTION	((DWORD)0x40000000)
#define OSTF_BEST_ENCRYPTION			((DWORD)0x20000000)



#define PR_PROFILE_OPEN_FLAGS			PROP_TAG( PT_LONG, pidProfileMin+0x09)
#define PR_PROFILE_TYPE					PROP_TAG( PT_LONG, pidProfileMin+0x0A)
#define PR_PROFILE_MAILBOX				PROP_TAG( PT_STRING8, pidProfileMin+0x0B)
#define PR_PROFILE_SERVER				PROP_TAG( PT_STRING8, pidProfileMin+0x0C)
#define PR_PROFILE_SERVER_DN			PROP_TAG( PT_STRING8, pidProfileMin+0x14)



#define PR_PROFILE_FAVFLD_DISPLAY_NAME	PROP_TAG(PT_STRING8, pidProfileMin+0x0F)
#define PR_PROFILE_FAVFLD_COMMENT		PROP_TAG(PT_STRING8, pidProfileMin+0x15)
#define PR_PROFILE_ALLPUB_DISPLAY_NAME	PROP_TAG(PT_STRING8, pidProfileMin+0x16)
#define PR_PROFILE_ALLPUB_COMMENT		PROP_TAG(PT_STRING8, pidProfileMin+0x17)



#define PR_PROFILE_MOAB					PROP_TAG( PT_STRING8, pidSpecialMin + 0x0B )
#define PR_PROFILE_MOAB_GUID			PROP_TAG( PT_STRING8, pidSpecialMin + 0x0C )
#define PR_PROFILE_MOAB_SEQ				PROP_TAG( PT_LONG, pidSpecialMin + 0x0D )



#define PR_GET_PROPS_EXCLUDE_PROP_ID_LIST	PROP_TAG( PT_BINARY, pidSpecialMin + 0x0E )


#define PROFILE_VERSION						((ULONG)0x501)



#define CONFIG_SERVICE						((ULONG)0x00000001)
#define CONFIG_SHOW_STARTUP_UI				((ULONG)0x00000002)
#define CONFIG_SHOW_CONNECT_UI				((ULONG)0x00000004)
#define CONFIG_PROMPT_FOR_CREDENTIALS		((ULONG)0x00000008)
#define CONFIG_NO_AUTO_DETECT				((ULONG)0x00000010)
#define CONFIG_OST_CACHE_ONLY				((ULONG)0x00000020)



#define CONNECT_USE_ADMIN_PRIVILEGE			((ULONG)1)
#define CONNECT_NO_RPC_ENCRYPTION			((ULONG)2)
#define CONNECT_USE_SEPARATE_CONNECTION		((ULONG)4)
#define CONNECT_NO_UNDER_COVER_CONNECTION	((ULONG)8)
#define CONNECT_ANONYMOUS_ACCESS			((ULONG)16)
#define CONNECT_NO_NOTIFICATIONS			((ULONG)32)
#define CONNECT_NO_TABLE_NOTIFICATIONS		((ULONG)32) 
#define CONNECT_NO_ADDRESS_RESOLUTION		((ULONG)64)
#define CONNECT_RESTORE_DATABASE				((ULONG)128)




#define TRANSPORT_DOWNLOAD					((ULONG)1)
#define TRANSPORT_UPLOAD					((ULONG)2)



#define OPENSTORE_USE_ADMIN_PRIVILEGE		((ULONG)0x00000001)
#define OPENSTORE_PUBLIC					((ULONG)0x00000002)
#define OPENSTORE_HOME_LOGON				((ULONG)0x00000004)
#define OPENSTORE_TAKE_OWNERSHIP			((ULONG)0x00000008)
#define OPENSTORE_OVERRIDE_HOME_MDB			((ULONG)0x00000010)
#define OPENSTORE_TRANSPORT					((ULONG)0x00000020)
#define OPENSTORE_REMOTE_TRANSPORT			((ULONG)0x00000040)
#define OPENSTORE_INTERNET_ANONYMOUS		((ULONG)0x00000080)
#define OPENSTORE_ALTERNATE_SERVER			((ULONG)0x00000100) 
#define OPENSTORE_IGNORE_HOME_MDB			((ULONG)0x00000200) 
#define OPENSTORE_NO_MAIL					((ULONG)0x00000400) 
#define OPENSTORE_OVERRIDE_LAST_MODIFIER	((ULONG)0x00000800)
#define OPENSTORE_CALLBACK_LOGON			((ULONG)0x00001000) 
#define OPENSTORE_LOCAL						((ULONG)0x00002000)
#define OPENSTORE_FAIL_IF_NO_MAILBOX		((ULONG)0x00004000) 
#define OPENSTORE_CACHE_EXCHANGE			((ULONG)0x00008000)
#define OPENSTORE_CLI_WITH_NAMEDPROP_FIX	((ULONG)0x00010000) 
#define OPENSTORE_ENABLE_LAZY_LOGGING		((ULONG)0x00020000) 
#define OPENSTORE_CLI_WITH_REPLID_GUID_MAPPING_FIX	((ULONG)0x00040000) 
#define OPENSTORE_NO_LOCALIZATION			((ULONG)0x00080000) 
#define OPENSTORE_RESTORE_DATABASE			((ULONG)0x00100000)
#define OPENSTORE_XFOREST_MOVE				((ULONG)0x00200000) 




#define PROFILE_PRIMARY_USER				((ULONG)1)
#define PROFILE_DELEGATE					((ULONG)2)
#define PROFILE_PUBLIC_STORE				((ULONG)3)
#define PROFILE_SUBSCRIPTION				((ULONG)4)










#define pbExchangeProviderPrimaryUserGuid	"\x54\x94\xA1\xC0\x29\x7F\x10\x1B\xA5\x87\x08\x00\x2B\x2A\x25\x17"
#define pbExchangeProviderDelegateGuid		"\x9e\xb4\x77\x00\x74\xe4\x11\xce\x8c\x5e\x00\xaa\x00\x42\x54\xe2"
#define pbExchangeProviderPublicGuid		"\x78\xb2\xfa\x70\xaf\xf7\x11\xcd\x9b\xc8\x00\xaa\x00\x2f\xc4\x5a"
#define pbExchangeProviderXportGuid			"\xa9\x06\x40\xe0\xd6\x93\x11\xcd\xaf\x95\x00\xaa\x00\x4a\x35\xc3"
#define pbExchangeProviderLocalStoreGuid	"\x2D\xE5\x6B\xA1\x64\x6E\x11\xd2\x8D\x4E\x00\xC0\x4F\xAE\x23\x71"
#define pbExchangeProviderPersistStoreGuid	"\x98\xA2\x3D\x67\x62\xCF\x4d\x34\x82\x79\xDB\xFA\x6A\x50\x8B\x31"




	
#define PR_USER_ENTRYID					PROP_TAG( PT_BINARY, pidStoreMin+0x01)
#define PR_USER_NAME					PROP_TAG( PT_STRING8, pidStoreMin+0x02)

	
#define PR_MAILBOX_OWNER_ENTRYID		PROP_TAG( PT_BINARY, pidStoreMin+0x03)
#define PR_MAILBOX_OWNER_NAME			PROP_TAG( PT_STRING8, pidStoreMin+0x04)
#define PR_OOF_STATE					PROP_TAG( PT_BOOLEAN, pidStoreMin+0x05)


#define PR_MAX_SUBMIT_MESSAGE_SIZE		PROP_TAG( PT_LONG, 0x666D)
#define PR_PROHIBIT_SEND_QUOTA			PROP_TAG( PT_LONG, 0x666E)

	
#define PR_HIERARCHY_SERVER				PROP_TAG( PT_TSTRING, pidStoreMin+0x1B)


	
#define PR_SCHEDULE_FOLDER_ENTRYID		PROP_TAG( PT_BINARY, pidStoreMin+0x06)

	
#define PR_IPM_DAF_ENTRYID				PROP_TAG( PT_BINARY, pidStoreMin+0x07)

	
#define PR_NON_IPM_SUBTREE_ENTRYID				PROP_TAG( PT_BINARY, pidStoreMin+0x08)
#define PR_EFORMS_REGISTRY_ENTRYID				PROP_TAG( PT_BINARY, pidStoreMin+0x09)
#define PR_SPLUS_FREE_BUSY_ENTRYID				PROP_TAG( PT_BINARY, pidStoreMin+0x0A)
#define PR_OFFLINE_ADDRBOOK_ENTRYID				PROP_TAG( PT_BINARY, pidStoreMin+0x0B)
#define PR_NNTP_CONTROL_FOLDER_ENTRYID			PROP_TAG( PT_BINARY, pidSpecialMin+0x1B)
#define PR_EFORMS_FOR_LOCALE_ENTRYID			PROP_TAG( PT_BINARY, pidStoreMin+0x0C)
#define PR_FREE_BUSY_FOR_LOCAL_SITE_ENTRYID		PROP_TAG( PT_BINARY, pidStoreMin+0x0D)
#define PR_ADDRBOOK_FOR_LOCAL_SITE_ENTRYID		PROP_TAG( PT_BINARY, pidStoreMin+0x0E)
#define PR_NEWSGROUP_ROOT_FOLDER_ENTRYID		PROP_TAG( PT_BINARY, pidSpecialMin+0x1C)
#define PR_OFFLINE_MESSAGE_ENTRYID				PROP_TAG( PT_BINARY, pidStoreMin+0x0F)
#define PR_IPM_FAVORITES_ENTRYID				PROP_TAG( PT_BINARY, pidStoreMin+0x18)
#define PR_IPM_PUBLIC_FOLDERS_ENTRYID			PROP_TAG( PT_BINARY, pidStoreMin+0x19)
#define PR_FAVORITES_DEFAULT_NAME				PROP_TAG( PT_STRING8, pidStoreMin+0x1D)
#define PR_SYS_CONFIG_FOLDER_ENTRYID			PROP_TAG( PT_BINARY, pidStoreMin+0x1E)
#define PR_NNTP_ARTICLE_FOLDER_ENTRYID			PROP_TAG( PT_BINARY, pidSpecialMin+0x1A)
#define PR_EVENTS_ROOT_FOLDER_ENTRYID			PROP_TAG( PT_BINARY, pidSpecialMin+0xA)

	
#define PR_GW_MTSIN_ENTRYID				PROP_TAG( PT_BINARY, pidStoreMin+0x10)
#define PR_GW_MTSOUT_ENTRYID			PROP_TAG( PT_BINARY, pidStoreMin+0x11)
#define PR_TRANSFER_ENABLED				PROP_TAG( PT_BOOLEAN, pidStoreMin+0x12)




#define PR_TEST_LINE_SPEED				PROP_TAG( PT_BINARY, pidStoreMin+0x13)


#define PR_HIERARCHY_SYNCHRONIZER		PROP_TAG( PT_OBJECT, pidStoreMin+0x14)
#define PR_CONTENTS_SYNCHRONIZER		PROP_TAG( PT_OBJECT, pidStoreMin+0x15)
#define PR_COLLECTOR					PROP_TAG( PT_OBJECT, pidStoreMin+0x16)


#define PR_FAST_TRANSFER				PROP_TAG( PT_OBJECT, pidStoreMin+0x17)


#define PR_CHANGE_ADVISOR				PROP_TAG( PT_OBJECT, pidStoreMin+0x1C)


#define PR_CHANGE_NOTIFICATION_GUID		PROP_TAG( PT_CLSID, pidStoreMin+0x1F)



#define PR_STORE_OFFLINE				PROP_TAG( PT_BOOLEAN, pidStoreMin+0x1A)




#define PR_IN_TRANSIT					PROP_TAG( PT_BOOLEAN, pidStoreMin)


#define PR_REPLICATION_STYLE			PROP_TAG( PT_LONG, pidAdminMin)
#define PR_REPLICATION_SCHEDULE			PROP_TAG( PT_BINARY, pidAdminMin+0x01)
#define PR_REPLICATION_MESSAGE_PRIORITY PROP_TAG( PT_LONG, pidAdminMin+0x02)


#define PR_OVERALL_MSG_AGE_LIMIT		PROP_TAG( PT_LONG, pidAdminMin+0x03 )
#define PR_REPLICATION_ALWAYS_INTERVAL	PROP_TAG( PT_LONG, pidAdminMin+0x04 )
#define PR_REPLICATION_MSG_SIZE			PROP_TAG( PT_LONG, pidAdminMin+0x05 )


#define STYLE_ALWAYS_INTERVAL_DEFAULT	(ULONG) 15


#define REPLICATION_MESSAGE_SIZE_LIMIT_DEFAULT	(ULONG) 300


#define STYLE_NEVER				(ULONG) 0	
#define STYLE_NORMAL			(ULONG) 1	
#define STYLE_ALWAYS			(ULONG) 2	
#define STYLE_DEFAULT			(ULONG) -1	








#define PR_SOURCE_KEY					PROP_TAG( PT_BINARY, pidExchangeNonXmitReservedMin+0x0)
#define PR_PARENT_SOURCE_KEY			PROP_TAG( PT_BINARY, pidExchangeNonXmitReservedMin+0x1)
#define PR_CHANGE_KEY					PROP_TAG( PT_BINARY, pidExchangeNonXmitReservedMin+0x2)
#define PR_PREDECESSOR_CHANGE_LIST		PROP_TAG( PT_BINARY, pidExchangeNonXmitReservedMin+0x3)





#define PR_SOURCE_FID					PROP_TAG(PT_I8, pidStoreNonTransMin+0x1F)









#define PR_CATALOG					PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x1B)


#define PR_CI_SEARCH_ENABLED		PROP_TAG(PT_BOOLEAN, pidStoreNonTransMin+0x1C)


#define PR_CI_NOTIFICATION_ENABLED	PROP_TAG(PT_BOOLEAN, pidStoreNonTransMin+0x1D)


#define PR_MAX_CACHED_VIEWS			PROP_TAG(PT_LONG, pidStoreNonTransMin+0x28)




#define PR_MAX_INDICES				PROP_TAG(PT_LONG, pidStoreNonTransMin+0x1E)


#define PR_IMPLIED_RESTRICTIONS		PROP_TAG( PT_MV_BINARY, pidSpecialMin+0x0F)


#define PR_FOLDER_CHILD_COUNT		PROP_TAG( PT_LONG, pidFolderMin)
#define PR_RIGHTS					PROP_TAG( PT_LONG, pidFolderMin+0x01)
#define PR_ACL_TABLE				PROP_TAG( PT_OBJECT, pidExchangeXmitReservedMin)
#define PR_RULES_TABLE				PROP_TAG( PT_OBJECT, pidExchangeXmitReservedMin+0x1)
#define PR_HAS_RULES				PROP_TAG( PT_BOOLEAN, pidFolderMin+0x02)
#define PR_HAS_MODERATOR_RULES		PROP_TAG( PT_BOOLEAN, pidFolderMin+0x07 )


#define PR_ADDRESS_BOOK_ENTRYID		PROP_TAG( PT_BINARY, pidFolderMin+0x03)


#define PR_ACL_DATA					PROP_TAG( PT_BINARY, pidExchangeXmitReservedMin)
#define PR_RULES_DATA				PROP_TAG( PT_BINARY, pidExchangeXmitReservedMin+0x1)
#define PR_EXTENDED_ACL_DATA		PROP_TAG( PT_BINARY, pidExchangeXmitReservedMin+0x1E)
#define PR_FOLDER_DESIGN_FLAGS		PROP_TAG( PT_LONG, pidExchangeXmitReservedMin+0x2)
#define PR_DESIGN_IN_PROGRESS		PROP_TAG( PT_BOOLEAN, pidExchangeXmitReservedMin+0x4)
#define PR_SECURE_ORIGINATION		PROP_TAG( PT_BOOLEAN, pidExchangeXmitReservedMin+0x5)


#define PR_PUBLISH_IN_ADDRESS_BOOK		PROP_TAG( PT_BOOLEAN, pidExchangeXmitReservedMin+0x6)
#define PR_RESOLVE_METHOD				PROP_TAG( PT_LONG,	pidExchangeXmitReservedMin+0x7)
#define PR_ADDRESS_BOOK_DISPLAY_NAME	PROP_TAG( PT_TSTRING, pidExchangeXmitReservedMin+0x8)


#define PR_EFORMS_LOCALE_ID			PROP_TAG( PT_LONG, pidExchangeXmitReservedMin+0x9)


#define PR_REPLICA_LIST				PROP_TAG( PT_BINARY, pidAdminMin+0x8)
#define PR_OVERALL_AGE_LIMIT		PROP_TAG( PT_LONG, pidAdminMin+0x9)


#define PR_IS_NEWSGROUP_ANCHOR		PROP_TAG( PT_BOOLEAN, pidAdminMin+0x06)
#define PR_IS_NEWSGROUP				PROP_TAG( PT_BOOLEAN, pidAdminMin+0x07)
#define PR_NEWSGROUP_COMPONENT		PROP_TAG( PT_STRING8, pidAdminMin+0x15)
#define PR_INTERNET_NEWSGROUP_NAME	PROP_TAG( PT_STRING8, pidAdminMin+0x17)
#define PR_NEWSFEED_INFO			PROP_TAG( PT_BINARY,  pidAdminMin+0x16)


#define PR_PREVENT_MSG_CREATE		PROP_TAG( PT_BOOLEAN, pidExchangeNonXmitReservedMin+0x14)


#define PR_IMAP_INTERNAL_DATE		PROP_TAG( PT_SYSTIME, pidExchangeNonXmitReservedMin+0x15)



#define PR_INBOUND_NEWSFEED_DN		PROP_TAG( PT_STRING8, pidSpecialMin+0x1D)
#define PR_OUTBOUND_NEWSFEED_DN		PROP_TAG( PT_STRING8, pidSpecialMin+0x1E)


#define PR_INTERNET_CHARSET			PROP_TAG( PT_TSTRING, pidAdminMin+0xA)


#define RESOLVE_METHOD_DEFAULT					((LONG)0) 
#define RESOLVE_METHOD_LAST_WRITER_WINS			((LONG)1) 
#define RESOLVE_METHOD_NO_CONFLICT_NOTIFICATION ((LONG)2) 


#define PR_PUBLIC_FOLDER_ENTRYID	PROP_TAG( PT_BINARY, pidFolderMin+0x04)


#define PR_HIERARCHY_CHANGE_NUM		PROP_TAG( PT_LONG, pidFolderMin+0x06)


#define PR_USER_SID					PROP_TAG(PT_BINARY, PROP_ID(ptagSearchState)) 
#define PR_CREATOR_TOKEN			PR_USER_SID









#define PR_HAS_NAMED_PROPERTIES			PROP_TAG(PT_BOOLEAN, pidMessageReadOnlyMin+0x0A)


#define PR_CREATOR_NAME					PROP_TAG(PT_TSTRING, pidExchangeXmitReservedMin+0x18)
#define PR_CREATOR_ENTRYID				PROP_TAG(PT_BINARY, pidExchangeXmitReservedMin+0x19)
#define PR_LAST_MODIFIER_NAME			PROP_TAG(PT_TSTRING, pidExchangeXmitReservedMin+0x1A)
#define PR_LAST_MODIFIER_ENTRYID		PROP_TAG(PT_BINARY, pidExchangeXmitReservedMin+0x1B)
#define PR_REPLY_RECIPIENT_SMTP_PROXIES PROP_TAG(PT_TSTRING, pidExchangeXmitReservedMin+0x1C)


#define PR_HAS_DAMS						PROP_TAG( PT_BOOLEAN, pidExchangeXmitReservedMin+0x0A)
#define PR_RULE_TRIGGER_HISTORY			PROP_TAG( PT_BINARY, pidExchangeXmitReservedMin+0x12)
#define PR_MOVE_TO_STORE_ENTRYID		PROP_TAG( PT_BINARY, pidExchangeXmitReservedMin+0x13)
#define PR_MOVE_TO_FOLDER_ENTRYID		PROP_TAG( PT_BINARY, pidExchangeXmitReservedMin+0x14)


#define PR_REPLICA_SERVER				PROP_TAG(PT_TSTRING, pidMessageReadOnlyMin+0x04)
#define PR_REPLICA_VERSION				PROP_TAG(PT_I8, pidMessageReadOnlyMin+0x0B)


#define PR_CREATOR_SID								PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x18)
#define PR_LAST_MODIFIER_SID						PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x19)
#define PR_SENDER_SID								PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x0d)
#define PR_SENT_REPRESENTING_SID					PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x0e)
#define PR_ORIGINAL_SENDER_SID						PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x0f)
#define PR_ORIGINAL_SENT_REPRESENTING_SID			PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x10)
#define PR_READ_RECEIPT_SID							PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x11)
#define PR_REPORT_SID								PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x12)
#define PR_ORIGINATOR_SID							PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x13)
#define PR_REPORT_DESTINATION_SID					PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x14)
#define PR_ORIGINAL_AUTHOR_SID						PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x15)
#define PR_RECEIVED_BY_SID							PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x16)
#define PR_RCVD_REPRESENTING_SID					PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x17)

#define PR_TRUST_SENDER_NO							0x00000000L
#define PR_TRUST_SENDER_YES							0x00000001L
#define PR_TRUST_SENDER								PROP_TAG(PT_LONG,	pidStoreNonTransMin+0x39)


#define PR_CREATOR_SID_AS_XML						PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x2C)
#define PR_LAST_MODIFIER_SID_AS_XML					PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x2D)
#define PR_SENDER_SID_AS_XML						PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x2E)
#define PR_SENT_REPRESENTING_SID_AS_XML				PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x2F)
#define PR_ORIGINAL_SENDER_SID_AS_XML				PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x30)
#define PR_ORIGINAL_SENT_REPRESENTING_SID_AS_XML	PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x31)
#define PR_READ_RECEIPT_SID_AS_XML					PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x32)
#define PR_REPORT_SID_AS_XML						PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x33)
#define PR_ORIGINATOR_SID_AS_XML					PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x34)
#define PR_REPORT_DESTINATION_SID_AS_XML			PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x35)
#define PR_ORIGINAL_AUTHOR_SID_AS_XML				PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x36)
#define PR_RECEIVED_BY_SID_AS_XML					PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x37)
#define PR_RCVD_REPRESENTING_SID_AS_XML				PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x38)





#define PR_MERGE_MIDSET_DELETED						PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x3a)  
#define PR_RESERVE_RANGE_OF_IDS						PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x3b)  





#define PR_FID_VID						PROP_TAG(PT_BINARY, pidMessageReadOnlyMin+0x0C)
#define PR_FID_MID						PR_FID_VID	 


#define PR_ORIGIN_ID					PROP_TAG( PT_BINARY, pidMessageReadOnlyMin+0x0D)




#define PR_RANK							PROP_TAG( PT_LONG, pidAdminMin+0x82 )




#define PR_MSG_FOLD_TIME				PROP_TAG( PT_SYSTIME, pidMessageReadOnlyMin+0x14)
#define PR_ICS_CHANGE_KEY				PROP_TAG( PT_BINARY, pidMessageReadOnlyMin+0x15)

#define PR_DEFERRED_SEND_NUMBER			PROP_TAG( PT_LONG, pidExchangeXmitReservedMin+0xB)
#define PR_DEFERRED_SEND_UNITS			PROP_TAG( PT_LONG, pidExchangeXmitReservedMin+0xC)
#define PR_EXPIRY_NUMBER				PROP_TAG( PT_LONG, pidExchangeXmitReservedMin+0xD)
#define PR_EXPIRY_UNITS					PROP_TAG( PT_LONG, pidExchangeXmitReservedMin+0xE)


#define PR_DEFERRED_SEND_TIME			PROP_TAG( PT_SYSTIME, pidExchangeXmitReservedMin+0xF)


#define PR_GW_ADMIN_OPERATIONS			PROP_TAG( PT_LONG, pidMessageWriteableMin)


#define PR_P1_CONTENT					PROP_TAG( PT_BINARY, 0x1100)
#define PR_P1_CONTENT_TYPE				PROP_TAG( PT_BINARY, 0x1101)


#define PR_CLIENT_ACTIONS				PROP_TAG(PT_BINARY, pidMessageReadOnlyMin+0x5)
#define PR_DAM_ORIGINAL_ENTRYID			PROP_TAG(PT_BINARY, pidMessageReadOnlyMin+0x6)
#define PR_DAM_BACK_PATCHED				PROP_TAG( PT_BOOLEAN, pidMessageReadOnlyMin+0x7)


#define PR_RULE_ERROR					PROP_TAG(PT_LONG, pidMessageReadOnlyMin+0x8)
#define PR_RULE_ACTION_TYPE				PROP_TAG(PT_LONG, pidMessageReadOnlyMin+0x9)
#define PR_RULE_ACTION_NUMBER			PROP_TAG(PT_LONG, pidMessageReadOnlyMin+0x10)
#define PR_RULE_FOLDER_ENTRYID			PROP_TAG(PT_BINARY, pidMessageReadOnlyMin+0x11)




#define PR_INTERNET_CONTENT				PROP_TAG(PT_BINARY, pidMessageWriteableMin+0x1)
#define PR_INTERNET_CONTENT_HANDLE		PROP_TAG(PT_FILE_HANDLE, pidMessageWriteableMin+0x1)
#define PR_INTERNET_CONTENT_EA			PROP_TAG(PT_FILE_EA, pidMessageWriteableMin+0x1)


#define PR_DOTSTUFF_STATE				PROP_TAG(PT_LONG, pidUserNonTransmitMin+0x1)


#define PR_MIME_SIZE					PROP_TAG(PT_LONG, 0x6746)
#define PR_MIME_SIZE_EXTENDED			PROP_TAG(PT_I8, 0x6746)



#define PR_FILE_SIZE					PROP_TAG(PT_LONG, 0x6747)
#define PR_FILE_SIZE_EXTENDED			PROP_TAG(PT_I8, 0x6747)


#define PR_MSG_EDITOR_FORMAT			PROP_TAG( PT_LONG, 0x5909 )

#define EDITOR_FORMAT_DONTKNOW			((ULONG)0)
#define EDITOR_FORMAT_PLAINTEXT			((ULONG)1)
#define EDITOR_FORMAT_HTML				((ULONG)2)
#define EDITOR_FORMAT_RTF				((ULONG)3)

#ifdef	pidInternalWriteableNonTransMin
#if pidInternalWritableNonTranMin - 0x6740
#pragma error("pidInternalWritableNonTransMin definition has changed, must change definition of PR_MIME_SIZE")
#endif
#endif



#define PR_CONVERSION_STATE				PROP_TAG(PT_LONG, PROP_ID(ptagAdminNickName))




#define PR_HTML						   PROP_TAG( PT_BINARY, PROP_ID( PR_BODY_HTML ) )





#define PR_ACTIVE_USER_ENTRYID			PROP_TAG(PT_BINARY, pidMessageReadOnlyMin+0x12)


#define PR_CONFLICT_ENTRYID				PROP_TAG(PT_BINARY, pidExchangeXmitReservedMin+0x10)


#define PR_MESSAGE_LOCALE_ID			PROP_TAG(PT_LONG, pidExchangeXmitReservedMin+0x11)
#define PR_MESSAGE_CODEPAGE				PROP_TAG( PT_LONG, pidExchangeXmitReservedMin+0x1D)


#define PR_STORAGE_QUOTA_LIMIT			PROP_TAG(PT_LONG, pidExchangeXmitReservedMin+0x15)
#define PR_EXCESS_STORAGE_USED			PROP_TAG(PT_LONG, pidExchangeXmitReservedMin+0x16)
#define PR_SVR_GENERATING_QUOTA_MSG		PROP_TAG(PT_TSTRING, pidExchangeXmitReservedMin+0x17)


#define PR_DELEGATED_BY_RULE			PROP_TAG( PT_BOOLEAN, pidExchangeXmitReservedMin+0x3)


#define MSGSTATUS_IN_CONFLICT			((ULONG) 0x800)


#define MSGSTATUS_MDNSENT			((ULONG) 0x4000)




#define ENV_BLANK						((ULONG)0x00000000)
#define ENV_RECIP_NUM					((ULONG)0x00000001)
#define ENV_MSG_EXT						((ULONG)0x00000002)
#define ENV_RECIP_EXT					((ULONG)0x00000004)



#define PR_X400_ENVELOPE_TYPE			PROP_TAG(PT_LONG, pidMessageReadOnlyMin+0x13)
#define X400_ENV_PLAIN					(ENV_BLANK) 
#define X400_ENV_VALID_RECIP			(ENV_RECIP_NUM | ENV_MSG_EXT)					
#define X400_ENV_FULL_EXT				(ENV_RECIP_NUM | ENV_MSG_EXT | ENV_RECIP_EXT)	




#define AUTO_RESPONSE_SUPPRESS_DR			((ULONG)0x00000001)
#define AUTO_RESPONSE_SUPPRESS_NDR			((ULONG)0x00000002)
#define AUTO_RESPONSE_SUPPRESS_RN			((ULONG)0x00000004)
#define AUTO_RESPONSE_SUPPRESS_NRN			((ULONG)0x00000008)
#define AUTO_RESPONSE_SUPPRESS_OOF			((ULONG)0x00000010)
#define AUTO_RESPONSE_SUPPRESS_AUTO_REPLY	((ULONG)0x00000020)


#define AUTO_RESPONSE_SUPPRESS_NORFC821FROM ((ULONG)0x00000040)

#define PR_AUTO_RESPONSE_SUPPRESS		PROP_TAG(PT_LONG, pidExchangeXmitReservedMin - 0x01)
#define PR_INTERNET_CPID				PROP_TAG(PT_LONG, pidExchangeXmitReservedMin - 0x02)

#define PR_SYNCEVENT_FIRED				PROP_TAG(PT_BOOLEAN, pidMessageReadOnlyMin + 0x0F)









#define PR_IN_CONFLICT					PROP_TAG(PT_BOOLEAN, pidAttachReadOnlyMin)










#define PR_DELETED_ON							PROP_TAG(PT_SYSTIME, pidSpecialMin+0x1F)



#define PR_DELETED_MSG_COUNT					PROP_TAG(PT_LONG, pidFolderMin+0x08)
#define PR_DELETED_ASSOC_MSG_COUNT				PROP_TAG(PT_LONG, pidFolderMin+0x0B)
#define PR_DELETED_FOLDER_COUNT					PROP_TAG(PT_LONG, pidFolderMin + 0x09)
#define PR_OLDEST_DELETED_ON					PROP_TAG(PT_SYSTIME, pidFolderMin + 0x0A)


#define PR_DELETED_MESSAGE_SIZE_EXTENDED		PROP_TAG(PT_I8, pidAdminMin+0xB)


#define PR_DELETED_NORMAL_MESSAGE_SIZE_EXTENDED PROP_TAG(PT_I8, pidAdminMin+0xC)


#define PR_DELETED_ASSOC_MESSAGE_SIZE_EXTENDED	PROP_TAG(PT_I8, pidAdminMin+0xD)




#define PR_RETENTION_AGE_LIMIT					PROP_TAG(PT_LONG, pidAdminMin+0x34)




#define PR_DISABLE_PERUSER_READ					PROP_TAG(PT_BOOLEAN, pidAdminMin+0x35)




#define PR_LAST_FULL_BACKUP						PROP_TAG(PT_SYSTIME, pidSpecialMin+0x15)





#define PR_URL_NAME						PROP_TAG(PT_TSTRING, pidAdminMin+0x77)	   
#define PR_URL_NAME_A					PROP_TAG(PT_STRING8, pidAdminMin+0x77)
#define PR_URL_NAME_W					PROP_TAG(PT_UNICODE, pidAdminMin+0x77)


#define PR_URL_COMP_NAME				PROP_TAG(PT_TSTRING, pidRenMsgFldMin+0x73)
#define PR_URL_COMP_NAME_A				PROP_TAG(PT_STRING8, pidRenMsgFldMin+0x73)
#define PR_URL_COMP_NAME_W				PROP_TAG(PT_UNICODE, pidRenMsgFldMin+0x73)


#define PR_PARENT_URL_NAME				PROP_TAG(PT_TSTRING, pidAdminMin+0x7D) 
#define PR_PARENT_URL_NAME_A			PROP_TAG(PT_STRING8, pidAdminMin+0x7D)
#define PR_PARENT_URL_NAME_W			PROP_TAG(PT_UNICODE, pidAdminMin+0x7D)


#define PR_FLAT_URL_NAME				PROP_TAG(PT_TSTRING, pidAdminMin+0x7E) 
#define PR_FLAT_URL_NAME_A				PROP_TAG(PT_STRING8, pidAdminMin+0x7E)
#define PR_FLAT_URL_NAME_W				PROP_TAG(PT_UNICODE, pidAdminMin+0x7E)


#define PR_SRC_URL_NAME					PROP_TAG(PT_TSTRING, pidAdminMin+0x7F) 
#define PR_SRC_URL_NAME_A				PROP_TAG(PT_STRING8, pidAdminMin+0x7F)
#define PR_SRC_URL_NAME_W				PROP_TAG(PT_UNICODE, pidAdminMin+0x7F)








#define WSZ_URL_FLAT_FOLDER_SPACE		L"/-FlatUrlSpace-/"
#define cwchUrlFlatFolderSpace			16


#define PR_SECURE_IN_SITE				PROP_TAG(PT_BOOLEAN, pidAdminMin+0xE)





#define PR_LOCAL_COMMIT_TIME			PROP_TAG(PT_SYSTIME, pidAdminMin+0x79)





#define PR_LOCAL_COMMIT_TIME_MAX		PROP_TAG(PT_SYSTIME, pidAdminMin+0x7a)








#define PR_DELETED_COUNT_TOTAL			PROP_TAG(PT_LONG, pidAdminMin+0x7b)






#define PR_AUTO_RESET				PROP_TAG(PT_MV_CLSID, pidAdminMin+0x7c)











#define PR_LONGTERM_ENTRYID_FROM_TABLE	PROP_TAG(PT_BINARY, pidSpecialMin)



#define PR_SUBFOLDER					PROP_TAG(PT_BOOLEAN, pidAdminMin+0x78)










#define PR_ORIGINATOR_NAME				PROP_TAG( PT_TSTRING, pidMessageWriteableMin+0x3)
#define PR_ORIGINATOR_ADDR				PROP_TAG( PT_TSTRING, pidMessageWriteableMin+0x4)
#define PR_ORIGINATOR_ADDRTYPE			PROP_TAG( PT_TSTRING, pidMessageWriteableMin+0x5)
#define PR_ORIGINATOR_ENTRYID			PROP_TAG( PT_BINARY, pidMessageWriteableMin+0x6)
#define PR_ARRIVAL_TIME					PROP_TAG( PT_SYSTIME, pidMessageWriteableMin+0x7)
#define PR_TRACE_INFO					PROP_TAG( PT_BINARY, pidMessageWriteableMin+0x8)
#define PR_INTERNAL_TRACE_INFO			PROP_TAG( PT_BINARY, pidMessageWriteableMin+0x12)
#define PR_SUBJECT_TRACE_INFO			PROP_TAG( PT_BINARY, pidMessageWriteableMin+0x9)
#define PR_RECIPIENT_NUMBER				PROP_TAG( PT_LONG, pidMessageWriteableMin+0xA)
#define PR_MTS_SUBJECT_ID				PROP_TAG(PT_BINARY, pidMessageWriteableMin+0xB)
#define PR_REPORT_DESTINATION_NAME		PROP_TAG(PT_TSTRING, pidMessageWriteableMin+0xC)
#define PR_REPORT_DESTINATION_ENTRYID	PROP_TAG(PT_BINARY, pidMessageWriteableMin+0xD)
#define PR_CONTENT_SEARCH_KEY			PROP_TAG(PT_BINARY, pidMessageWriteableMin+0xE)
#define PR_FOREIGN_ID					PROP_TAG(PT_BINARY, pidMessageWriteableMin+0xF)
#define PR_FOREIGN_REPORT_ID			PROP_TAG(PT_BINARY, pidMessageWriteableMin+0x10)
#define PR_FOREIGN_SUBJECT_ID			PROP_TAG(PT_BINARY, pidMessageWriteableMin+0x11)
#define PR_PROMOTE_PROP_ID_LIST			PROP_TAG(PT_BINARY, pidMessageWriteableMin+0x13)
#define PR_MTS_ID						PR_MESSAGE_SUBMISSION_ID
#define PR_MTS_REPORT_ID				PR_MESSAGE_SUBMISSION_ID









#define MAX_ADMD_NAME_SIZ		17
#define MAX_PRMD_NAME_SIZ		17
#define MAX_COUNTRY_NAME_SIZ	4
#define MAX_MTA_NAME_SIZ		33

#define ADMN_PAD				3
#define PRMD_PAD				3
#define COUNTRY_PAD				0
#define MTA_PAD					3
#define PRMD_PAD_FOR_ACTIONS	2
#define MTA_PAD_FOR_ACTIONS		2

typedef struct {
	LONG	 lAction;				 
									 
	FILETIME ftArrivalTime;			 
									 
	FILETIME ftDeferredTime;		 
									 
	char	 rgchADMDName[MAX_ADMD_NAME_SIZ+ADMN_PAD];				
	char	 rgchCountryName[MAX_COUNTRY_NAME_SIZ+COUNTRY_PAD];		
	char	 rgchPRMDId[MAX_PRMD_NAME_SIZ+PRMD_PAD];				
	char	 rgchAttADMDName[MAX_ADMD_NAME_SIZ+ADMN_PAD];			
	char	 rgchAttCountryName[MAX_COUNTRY_NAME_SIZ+COUNTRY_PAD];	
	char	 rgchAttPRMDId[MAX_PRMD_NAME_SIZ+PRMD_PAD_FOR_ACTIONS]; 
	BYTE	 bAdditionalActions;									
}	TRACEENTRY, FAR * LPTRACEENTRY;

typedef struct {
	ULONG		cEntries;				
	TRACEENTRY	rgtraceentry[MAPI_DIM]; 
} TRACEINFO, FAR * LPTRACEINFO;

typedef struct
{
	LONG		lAction;				
	FILETIME	ftArrivalTime;			
	FILETIME	ftDeferredTime;			
	char		rgchADMDName[MAX_ADMD_NAME_SIZ+ADMN_PAD];				
	char		rgchCountryName[MAX_COUNTRY_NAME_SIZ+COUNTRY_PAD];		
	char		rgchPRMDId[MAX_PRMD_NAME_SIZ+PRMD_PAD];					
	char		rgchAttADMDName[MAX_ADMD_NAME_SIZ+ADMN_PAD];			
	char		rgchAttCountryName[MAX_COUNTRY_NAME_SIZ+COUNTRY_PAD];	
	char		rgchAttPRMDId[MAX_PRMD_NAME_SIZ+PRMD_PAD];				
	char		rgchMTAName[MAX_MTA_NAME_SIZ+MTA_PAD];					
	char		rgchAttMTAName[MAX_MTA_NAME_SIZ+MTA_PAD_FOR_ACTIONS];	
	BYTE		bAdditionalActions;										
}INTTRACEENTRY, *PINTTRACEENTRY;


typedef struct
{
	ULONG			cEntries;					
	INTTRACEENTRY	rgIntTraceEntry[MAPI_DIM];	
}INTTRACEINFO, *PINTTRACEINFO;












#define ROWLIST_REPLACE		((ULONG)1)

#define ROW_ADD				((ULONG)1)
#define ROW_MODIFY			((ULONG)2)
#define ROW_REMOVE			((ULONG)4)
#define ROW_EMPTY			(ROW_ADD|ROW_REMOVE)

typedef struct _ROWENTRY
{
	ULONG			ulRowFlags;
	ULONG			cValues;
	LPSPropValue	rgPropVals;
} ROWENTRY, FAR * LPROWENTRY;

typedef struct _ROWLIST
{
	ULONG			cEntries;
	ROWENTRY		aEntries[MAPI_DIM];
} ROWLIST, FAR * LPROWLIST;

#define EXCHANGE_IEXCHANGEMODIFYTABLE_METHODS(IPURE)					\
	MAPIMETHOD(GetLastError)											\
		(THIS_	HRESULT						hResult,					\
				ULONG						ulFlags,					\
				LPMAPIERROR FAR *			lppMAPIError) IPURE;		\
	MAPIMETHOD(GetTable)												\
		(THIS_	ULONG						ulFlags,					\
				LPMAPITABLE FAR *			lppTable) IPURE;			\
	MAPIMETHOD(ModifyTable)												\
		(THIS_	ULONG						ulFlags,					\
				LPROWLIST					lpMods) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeModifyTable
DECLARE_MAPI_INTERFACE_(IExchangeModifyTable, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEMODIFYTABLE_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeModifyTable,	LPEXCHANGEMODIFYTABLE);













#define SHOW_SOFT_DELETES		((ULONG) 0x00000002)
#define SHOW_SUBFOLDERS			((ULONG) 0x00000004)


#define MAPI_RESERVED1			((ULONG) 0x00010000)


#define MDB_OPEN_MSG_NO_BLOCK	((ULONG) 0x00000020)






#define MDB_SAVE_MSG_UNLOCK		((ULONG) 0x00000040)














#define DELETE_HARD_DELETE				((ULONG) 0x00000010)




#define PR_MEMBER_ID					PROP_TAG(PT_I8, pidSpecialMin+0x01)
#define PR_MEMBER_NAME					PROP_TAG(PT_TSTRING, pidSpecialMin+0x02)
#define PR_MEMBER_ENTRYID				PR_ENTRYID
#define PR_MEMBER_RIGHTS				PROP_TAG(PT_LONG, pidSpecialMin+0x03)


typedef DWORD RIGHTS;
#define frightsReadAny			0x0000001L
#define frightsCreate			0x0000002L
#define frightsEditOwned		0x0000008L
#define frightsDeleteOwned		0x0000010L
#define frightsEditAny			0x0000020L
#define frightsDeleteAny		0x0000040L
#define frightsCreateSubfolder	0x0000080L
#define frightsOwner			0x0000100L
#define frightsContact			0x0000200L	
#define frightsVisible			0x0000400L
#define rightsNone				0x00000000
#define rightsReadOnly			frightsReadAny
#define rightsReadWrite			(frightsReadAny|frightsEditAny)
#define rightsAll				0x00005FBL











#define fsdpermUserDeleteMailbox DELETE
#define fsdpermUserMailboxOwner 0x00000001
#define fsdpermUserSendAs		0x00000002
#define fsdpermUserPrimaryUser	0x00000004


#define sdpermUserGenericRead	  (STANDARD_RIGHTS_READ)


#define sdpermUserGenericExecute  (STANDARD_RIGHTS_EXECUTE)

#define sdpermUserGenericWrite	  (STANDARD_RIGHTS_WRITE | fsdpermUserDeleteMailbox)


#define sdpermUserGenericAll	  (STANDARD_RIGHTS_ALL | fsdpermUserMailboxOwner | fsdpermUserSendAs | fsdpermUserPrimaryUser)




typedef DWORD SDRIGHTS;

#define fsdrightReadBody			0x00000001		
#define fsdrightListContents		0x00000001		
#define fsdrightWriteBody			0x00000002		
#define fsdrightCreateItem			0x00000002		

#define fsdrightAppendMsg			0x00000004		
#define fsdrightCreateContainer		0x00000004		

#define fsdrightReadProperty		0x00000008		
#define fsdrightWriteProperty		0x00000010		

#define fsdrightExecute				0x00000020		
#define fsdrightReserved1			0x00000040		
#define fsdrightReadAttributes		0x00000080		
#define fsdrightWriteAttributes		0x00000100		

#define fsdrightWriteOwnProperty	0x00000200		
#define fsdrightDeleteOwnItem		0x00000400		
#define fsdrightViewItem			0x00000800
#define fsdrightOwner				0x00004000		
#define fsdrightContact				0x00008000		




#define fsdrightWriteSD				WRITE_DAC
#define fsdrightDelete				DELETE
#define fsdrightWriteOwner			WRITE_OWNER
#define fsdrightReadControl			READ_CONTROL
#define fsdrightSynchronize			SYNCHRONIZE

#define sdrightsNone			0x00000000
#define sdrightsBestAccess		MAXIMUM_ALLOWED
#define sdrightsReadOnly		GENERIC_READ
#define sdrightsReadWrite		GENERIC_READ | GENERIC_WRITE

#define sdrightsGenericRead			(fsdrightReadControl | fsdrightReadBody | fsdrightReadAttributes | fsdrightReadProperty | fsdrightViewItem |\
									 fsdrightSynchronize)
#define sdrightsGenericWrite		(fsdrightReadControl | fsdrightWriteBody | fsdrightWriteAttributes | fsdrightWriteProperty | \
									 fsdrightAppendMsg | fsdrightCreateItem | fsdrightDelete | fsdrightCreateContainer | \
									 fsdrightOwner | fsdrightSynchronize | fsdrightWriteSD | fsdrightWriteOwner)

#define sdrightsGenericExecute		(fsdrightReadControl | fsdrightReadAttributes | fsdrightExecute | fsdrightViewItem | fsdrightSynchronize)

#define sdrightsGenericAll			(fsdrightDelete | fsdrightReadProperty | fsdrightWriteProperty |\
									 fsdrightCreateItem | fsdrightCreateContainer | fsdrightReadControl | fsdrightWriteSD |\
									 fsdrightWriteOwner | fsdrightReadControl | \
									 fsdrightViewItem | fsdrightOwner | \
									 fsdrightWriteOwnProperty | fsdrightDeleteOwnItem  | fsdrightSynchronize | \
									 fsdrightExecute | fsdrightReserved1 | fsdrightReadAttributes | fsdrightWriteAttributes | \
									 fsdrightReadBody | fsdrightWriteBody | fsdrightSynchronize | fsdrightContact)




#define sdrightsFolderOwner (fsdrightWriteProperty | fsdrightOwner | fsdrightWriteSD | fsdrightDelete | \
							fsdrightWriteOwner | fsdrightWriteAttributes)




#define sdrightsFolders		(fsdrightDelete | fsdrightReadProperty | fsdrightReadAttributes | \
							fsdrightWriteProperty | fsdrightWriteAttributes | fsdrightWriteOwner | \
							fsdrightReadControl | fsdrightWriteSD | fsdrightExecute | \
							fsdrightCreateContainer | fsdrightViewItem | fsdrightOwner | \
							fsdrightContact | fsdrightCreateItem | fsdrightSynchronize | fsdrightListContents | fsdrightReserved1)







#define sdrightsItems		(fsdrightDelete | fsdrightReadBody | fsdrightReadAttributes | fsdrightReadProperty | \
							fsdrightWriteProperty | fsdrightWriteBody | fsdrightWriteAttributes | fsdrightReadControl | \
							fsdrightWriteOwner | fsdrightWriteSD | fsdrightViewItem | fsdrightWriteOwnProperty | \
							fsdrightDeleteOwnItem  | fsdrightSynchronize  | fsdrightExecute | fsdrightAppendMsg)






#define sdrightsIgnored		(fsdrightExecute | fsdrightAppendMsg | fsdrightContact | fsdrightReserved1)




#define msgrightsGenericRead		(sdrightsGenericRead & sdrightsItems)
#define msgrightsGenericWrite		(sdrightsGenericWrite & sdrightsItems)
#define msgrightsGenericExecute		(sdrightsGenericExecute & sdrightsItems)
#define msgrightsGenericAll			(sdrightsGenericAll & sdrightsItems)

#define fldrightsGenericRead		(sdrightsGenericRead & sdrightsFolders)
#define fldrightsGenericWrite		(sdrightsGenericWrite & sdrightsFolders)
#define fldrightsGenericExecute		(sdrightsGenericExecute & sdrightsFolders)
#define fldrightsGenericAll			(sdrightsGenericAll & sdrightsFolders)





#define EXCHANGE_RM_SET_EXPLICIT_SD 0x01




#define GUID_PROP_ID(pguid) ((pguid)->Data1 & 0xffff)
#define GUID_SUB_PROP_ID(pguid) ((pguid)->Data1 >> 16 & 0xffff)

#define SET_GUID_PROP_ID(pguid, ptag) (pguid)->Data1 = PROP_ID(ptag)
#define SET_GUID_SUB_PROP_ID(pguid, ptag, subptag) (pguid)->Data1 = (PROP_ID(ptag) | PROP_ID(subptag) << 16)

#define PROPERTY_GUID(ptag) { PROP_ID(ptag),			\
							0x6585, 0x11d3, \
							{0xb6, 0x19, 0x00, 0xaa, 0x00, 0x4b, 0x9c, 0x30}} \

#define SUB_PROPERTY_GUID(ptag, subptag) { PROP_ID(subptag) << 16 | PROP_ID(ptag),	\
							0x6585, 0x11d3,											\
							{0xb6, 0x19, 0x00, 0xaa, 0x00, 0x4b, 0x9c, 0x30}}		\





























#define SECURITY_DESCRIPTOR_TRANSFER_VERSION	0x0003

#define SECURITY_DESCRIPTOR_OF(pb)	(((BYTE *)(pb)) + *((WORD *)(pb)))
#define SECURITY_DESCRIPTOR_VERSION(pb) (*((WORD *)((pb) + sizeof(WORD))))
#define SECURITY_INFORMATION_OF(pb) (*((DWORD *)((pb) + sizeof(WORD) + sizeof(WORD))))
#define CbSecurityDescriptorHeader(pb)	(*((WORD *)(pb)))





#define FCheckSecurityDescriptorVersion(pb) (SECURITY_DESCRIPTOR_VERSION(pb) == SECURITY_DESCRIPTOR_TRANSFER_VERSION)




typedef BYTE ROLESCOPE;
#define ROLESCOPE_OBJECT	0x00		
#define ROLESCOPE_FOLDER	0x01		
#define ROLESCOPE_MAX		ROLESCOPE_FOLDER




#define SECURITY_EXCHANGE_AUTHORITY			  {0,0,0,0,0,8}




#define PR_XMT_SECURITY_ROLE_1			PROP_TAG(PT_BINARY,0x3d25)
#define PR_XMT_SECURITY_ROLE_1_AS_XML		PROP_TAG(PT_TSTRING,0x3d25)
#define PR_XMT_SECURITY_ROLE_2			PROP_TAG(PT_BINARY,0x3d26)
#define PR_XMT_SECURITY_ROLE_2_AS_XML		PROP_TAG(PT_TSTRING,0x3d26)
#define PR_XMT_SECURITY_ROLE_3			PROP_TAG(PT_BINARY,0x3d27)
#define PR_XMT_SECURITY_ROLE_3_AS_XML		PROP_TAG(PT_TSTRING,0x3d27)
#define PR_XMT_SECURITY_ROLE_4			PROP_TAG(PT_BINARY,0x3d28)
#define PR_XMT_SECURITY_ROLE_4_AS_XML		PROP_TAG(PT_TSTRING,0x3d28)
#define PR_XMT_SECURITY_ROLE_5			PROP_TAG(PT_BINARY,0x3d29)
#define PR_XMT_SECURITY_ROLE_5_AS_XML		PROP_TAG(PT_TSTRING,0x3d29)
#define PR_XMT_SECURITY_ROLE_6			PROP_TAG(PT_BINARY,0x3d2A)
#define PR_XMT_SECURITY_ROLE_6_AS_XML		PROP_TAG(PT_TSTRING,0x3d2A)
#define PR_XMT_SECURITY_ROLE_7			PROP_TAG(PT_BINARY,0x3d2B)
#define PR_XMT_SECURITY_ROLE_7_AS_XML		PROP_TAG(PT_TSTRING,0x3d2B)
#define PR_XMT_SECURITY_ROLE_8			PROP_TAG(PT_BINARY,0x3d2C)
#define PR_XMT_SECURITY_ROLE_8_AS_XML		PROP_TAG(PT_TSTRING,0x3d2C)
#define PR_NON_XMT_SECURITY_ROLE_1		PROP_TAG(PT_BINARY,0x0E7C)
#define PR_NON_XMT_SECURITY_ROLE_1_AS_XML	PROP_TAG(PT_TSTRING,0x0E7C)
#define PR_NON_XMT_SECURITY_ROLE_2		PROP_TAG(PT_BINARY,0x0E7D)
#define PR_NON_XMT_SECURITY_ROLE_2_AS_XML	PROP_TAG(PT_TSTRING,0x0E7D)
#define PR_NON_XMT_SECURITY_ROLE_3		PROP_TAG(PT_BINARY,0x0E7E)
#define PR_NON_XMT_SECURITY_ROLE_3_AS_XML	PROP_TAG(PT_TSTRING,0x0E7E)
#define PR_NON_XMT_SECURITY_ROLE_4		PROP_TAG(PT_BINARY,0x0E7F)
#define PR_NON_XMT_SECURITY_ROLE_4_AS_XML	PROP_TAG(PT_TSTRING,0x0E7F)
#define PR_NON_XMT_SECURITY_ROLE_5		PROP_TAG(PT_BINARY,0x0E80)
#define PR_NON_XMT_SECURITY_ROLE_5_AS_XML	PROP_TAG(PT_TSTRING,0x0E80)
#define PR_NON_XMT_SECURITY_ROLE_6		PROP_TAG(PT_BINARY,0x0E81)
#define PR_NON_XMT_SECURITY_ROLE_6_AS_XML	PROP_TAG(PT_TSTRING,0x0E81)
#define PR_NON_XMT_SECURITY_ROLE_7		PROP_TAG(PT_BINARY,0x0E82)
#define PR_NON_XMT_SECURITY_ROLE_7_AS_XML	PROP_TAG(PT_TSTRING,0x0E82)
#define PR_NON_XMT_SECURITY_ROLE_8		PROP_TAG(PT_BINARY,0x0E83)
#define PR_NON_XMT_SECURITY_ROLE_8_AS_XML	PROP_TAG(PT_TSTRING,0x0E83)





#define PT_SRESTRICTION				((ULONG) 0x00FD)
#define PT_ACTIONS					((ULONG) 0x00FE)












#define PT_FILE_HANDLE					((ULONG) 0x0103)
#define PT_FILE_EA						((ULONG) 0x0104)
#define PT_VIRTUAL						((ULONG) 0x0105)

#define		FVirtualProp(ptag)			(PROP_TYPE(ptag) == PT_VIRTUAL)
#define		FFileHandleProp(ptag)		(PROP_TYPE(ptag) == PT_FILE_HANDLE || PROP_TYPE(ptag) == PT_FILE_EA)


#define PR_RULE_ID						PROP_TAG(PT_I8, pidSpecialMin+0x04)
#define PR_RULE_IDS						PROP_TAG(PT_BINARY, pidSpecialMin+0x05)
#define PR_RULE_SEQUENCE				PROP_TAG(PT_LONG, pidSpecialMin+0x06)
#define PR_RULE_STATE					PROP_TAG(PT_LONG, pidSpecialMin+0x07)
#define PR_RULE_USER_FLAGS				PROP_TAG(PT_LONG, pidSpecialMin+0x08)
#define PR_RULE_CONDITION				PROP_TAG(PT_SRESTRICTION, pidSpecialMin+0x09)
#define PR_RULE_ACTIONS					PROP_TAG(PT_ACTIONS, pidSpecialMin+0x10)
#define PR_RULE_PROVIDER				PROP_TAG(PT_STRING8, pidSpecialMin+0x11)
#define PR_RULE_NAME					PROP_TAG(PT_TSTRING, pidSpecialMin+0x12)
#define PR_RULE_LEVEL					PROP_TAG(PT_LONG, pidSpecialMin+0x13)
#define PR_RULE_PROVIDER_DATA			PROP_TAG(PT_BINARY, pidSpecialMin+0x14)

#define PR_EXTENDED_RULE_ACTIONS		PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x59)
#define PR_EXTENDED_RULE_CONDITION		PROP_TAG(PT_BINARY, pidStoreNonTransMin+0x5a)
#define PR_EXTENDED_RULE_SIZE_LIMIT		PROP_TAG(PT_LONG, pidStoreNonTransMin+0x5b)





#define ST_DISABLED						0x0000
#define ST_ENABLED						0x0001
#define ST_ERROR						0x0002
#define ST_ONLY_WHEN_OOF				0x0004
#define ST_KEEP_OOF_HIST				0x0008
#define ST_EXIT_LEVEL					0x0010
#define ST_SKIP_IF_SCL_IS_SAFE			0x0020
#define ST_RULE_PARSE_ERROR				0x0040
#define ST_CLEAR_OOF_HIST			0x80000000


#define NULL_RESTRICTION	0xff


#define RELOP_MEMBER_OF_DL	100


typedef enum
{
	OP_MOVE = 1,
	OP_COPY,
	OP_REPLY,
	OP_OOF_REPLY,
	OP_DEFER_ACTION,
	OP_BOUNCE,
	OP_FORWARD,
	OP_DELEGATE,
	OP_TAG,
	OP_DELETE,
	OP_MARK_AS_READ,

} ACTTYPE;


#define szProviderModeratorRule		"MSFT:MR"
#define wszProviderModeratorRule	L"MSFT:MR"




#define DO_NOT_SEND_TO_ORIGINATOR		1
#define STOCK_REPLY_TEMPLATE			2


#define FWD_PRESERVE_SENDER				1
#define FWD_DO_NOT_MUNGE_MSG			2
#define FWD_AS_ATTACHMENT				4


#define BOUNCE_MESSAGE_SIZE_TOO_LARGE	(SCODE) MAPI_DIAG_LENGTH_CONSTRAINT_VIOLATD
#define BOUNCE_FORMS_MISMATCH			(SCODE) MAPI_DIAG_RENDITION_UNSUPPORTED
#define BOUNCE_ACCESS_DENIED			(SCODE) MAPI_DIAG_MAIL_REFUSED


#define szReplyTemplateMsgClassPrefix	"IPM.Note.Rules.ReplyTemplate."
#define szOofTemplateMsgClassPrefix		"IPM.Note.Rules.OofTemplate."


typedef struct _action
{
	ACTTYPE		acttype;

	
	ULONG		ulActionFlavor;

	
	
	LPSRestriction	lpRes;

	
	LPSPropTagArray lpPropTagArray;

	
	ULONG		ulFlags;

	
	ULONG		dwAlignPad;

	union
	{
		
		struct
		{
			ULONG		cbStoreEntryId;
			LPENTRYID	lpStoreEntryId;
			ULONG		cbFldEntryId;
			LPENTRYID	lpFldEntryId;
		} actMoveCopy;

		
		struct
		{
			ULONG		cbEntryId;
			LPENTRYID	lpEntryId;
			GUID		guidReplyTemplate;
		} actReply;

		
		struct
		{
			ULONG		cbData;
			BYTE		*pbData;
		} actDeferAction;

		
		SCODE			scBounceCode;

		
		LPADRLIST		lpadrlist;

		
		SPropValue		propTag;
	};
} ACTION, FAR * LPACTION;


#define EDK_RULES_VERSION		1


typedef struct _actions
{
	ULONG		ulVersion;		
	UINT		cActions;
	LPACTION	lpAction;
} ACTIONS;

#ifdef __cplusplus
extern "C" {
#endif
HRESULT WINAPI
HrSerializeSRestriction(IMAPIProp * pprop, LPSRestriction prest, BYTE ** ppbRest, ULONG * pcbRest);

HRESULT WINAPI
HrDeserializeSRestriction(IMAPIProp * pprop, BYTE * pbRest, ULONG cbRest, LPSRestriction * pprest);

HRESULT WINAPI
HrSerializeActions(IMAPIProp * pprop, ACTIONS * pActions, BYTE ** ppbActions, ULONG * pcbActions);

HRESULT WINAPI
HrDeserializeActions(IMAPIProp * pprop, BYTE * pbActions, ULONG cbActions, ACTIONS ** ppActions);
#ifdef __cplusplus
} 
#endif


#define szDamMsgClass		"IPC.Microsoft Exchange 4.0.Deferred Action"
#define szDemMsgClass		"IPC.Microsoft Exchange 4.0.Deferred Error"

#define szExRuleMsgClass	"IPM.ExtendedRule.Message"
#define wszExRuleMsgClass	L"IPM.ExtendedRule.Message"





#define RULE_ERR_UNKNOWN		1			
#define RULE_ERR_LOAD			2			
#define RULE_ERR_DELIVERY		3			
#define RULE_ERR_PARSING		4			
#define RULE_ERR_CREATE_DAE		5			
#define RULE_ERR_NO_FOLDER		6			
#define RULE_ERR_NO_RIGHTS		7			
#define RULE_ERR_CREATE_DAM		8			
#define RULE_ERR_NO_SENDAS		9			
#define RULE_ERR_NO_TEMPLATE	10			
#define RULE_ERR_EXECUTION		11			
#define RULE_ERR_QUOTA_EXCEEDED 12			
#define RULE_ERR_TOO_MANY_RECIPS	13			

#define RULE_ERR_FIRST		RULE_ERR_UNKNOWN
#define RULE_ERR_LAST		RULE_ERR_TOO_MANY_RECIPS









#define EXCHANGE_IEXCHANGERULEACTION_METHODS(IPURE)						\
	MAPIMETHOD(ActionCount)												\
		(THIS_	ULONG FAR *					lpcActions) IPURE;			\
	MAPIMETHOD(GetAction)												\
		(THIS_	ULONG						ulActionNumber,				\
				LARGE_INTEGER	*			lpruleid,					\
				LPACTION FAR *				lppAction) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeRuleAction
DECLARE_MAPI_INTERFACE_(IExchangeRuleAction, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGERULEACTION_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeRuleAction, LPEXCHANGERULEACTION);









#define EXCHANGE_IEXCHANGEMANAGESTORE_METHODS(IPURE)					\
	MAPIMETHOD(CreateStoreEntryID)										\
		(THIS_	LPSTR						lpszMsgStoreDN,				\
				LPSTR						lpszMailboxDN,				\
				ULONG						ulFlags,					\
				ULONG FAR *					lpcbEntryID,				\
				LPENTRYID FAR *				lppEntryID) IPURE;			\
	MAPIMETHOD(EntryIDFromSourceKey)									\
		(THIS_	ULONG						cFolderKeySize,				\
				BYTE FAR *					lpFolderSourceKey,			\
				ULONG						cMessageKeySize,			\
				BYTE FAR *					lpMessageSourceKey,			\
				ULONG FAR *					lpcbEntryID,				\
				LPENTRYID FAR *				lppEntryID) IPURE;			\
	MAPIMETHOD(GetRights)												\
		(THIS_	ULONG						cbUserEntryID,				\
				LPENTRYID					lpUserEntryID,				\
				ULONG						cbEntryID,					\
				LPENTRYID					lpEntryID,					\
				ULONG FAR *					lpulRights) IPURE;			\
	MAPIMETHOD(GetMailboxTable)											\
		(THIS_	LPSTR						lpszServerName,				\
				LPMAPITABLE FAR *			lppTable,					\
				ULONG						ulFlags) IPURE;				\
	MAPIMETHOD(GetPublicFolderTable)									\
		(THIS_	LPSTR						lpszServerName,				\
				LPMAPITABLE FAR *			lppTable,					\
				ULONG						ulFlags) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeManageStore
DECLARE_MAPI_INTERFACE_(IExchangeManageStore, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeManageStore, LPEXCHANGEMANAGESTORE);









#define EXCHANGE_IEXCHANGEMANAGESTORE2_METHODS(IPURE)					\
	MAPIMETHOD(CreateNewsgroupNameEntryID)								\
		(THIS_	LPSTR						lpszNewsgroupName,			\
				ULONG FAR *					lpcbEntryID,				\
				LPENTRYID FAR *				lppEntryID) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeManageStore2
DECLARE_MAPI_INTERFACE_(IExchangeManageStore2, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE2_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeManageStore2, LPEXCHANGEMANAGESTORE2);










#define EXCHANGE_IEXCHANGEMANAGESTORE3_METHODS(IPURE)					\
	MAPIMETHOD(GetMailboxTableOffset)											\
		(THIS_	LPSTR						lpszServerName,			\
				LPMAPITABLE FAR *			lppTable,					\
				ULONG						ulFlags,					\
				UINT						uOffset) IPURE;

#undef		 INTERFACE
#define		 INTERFACE  IExchangeManageStore3
DECLARE_MAPI_INTERFACE_(IExchangeManageStore3, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE2_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE3_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeManageStore3, LPEXCHANGEMANAGESTORE3);










#define EXCHANGE_IEXCHANGEMANAGESTORE4_METHODS(IPURE)					\
	MAPIMETHOD(GetPublicFolderTableOffset)									\
		(THIS_	LPSTR						lpszServerName,				\
				LPMAPITABLE FAR *			lppTable,					\
				ULONG						ulFlags,					\
				UINT						uOffset) IPURE;

#undef		 INTERFACE
#define		 INTERFACE  IExchangeManageStore4
DECLARE_MAPI_INTERFACE_(IExchangeManageStore4, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE2_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE3_METHODS(PURE)
	EXCHANGE_IEXCHANGEMANAGESTORE4_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeManageStore4, LPEXCHANGEMANAGESTORE4);










#define EXCHANGE_IEXCHANGENNTPNEWSFEED_METHODS(IPURE)					\
	MAPIMETHOD(Configure)												\
		(THIS_	LPSTR						lpszNewsfeedDN,				\
				ULONG						cValues,					\
				LPSPropValue				lpIMailPropArray) IPURE;	\
	MAPIMETHOD(CheckMsgIds)												\
		(THIS_	LPSTR						lpszMsgIds,					\
				ULONG FAR *					lpcfWanted,					\
				BYTE FAR **					lppfWanted) IPURE;			\
	MAPIMETHOD(OpenArticleStream)										\
		(THIS_	LPSTREAM FAR *				lppStream) IPURE;			\


#undef		 INTERFACE
#define		 INTERFACE	IExchangeNntpNewsfeed
DECLARE_MAPI_INTERFACE_(IExchangeNntpNewsfeed, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGENNTPNEWSFEED_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeNntpNewsfeed, LPEXCHANGENNTPNEWSFEED);


#define PR_NT_USER_NAME							PROP_TAG(PT_TSTRING, pidAdminMin+0x10)






#define PR_LAST_LOGON_TIME						PROP_TAG(PT_SYSTIME, pidAdminMin+0x12 )
#define PR_LAST_LOGOFF_TIME						PROP_TAG(PT_SYSTIME, pidAdminMin+0x13 )
#define PR_STORAGE_LIMIT_INFORMATION			PROP_TAG(PT_LONG, pidAdminMin+0x14 )



#define PR_INTERNET_MDNS						PROP_TAG(PT_BOOLEAN, PROP_ID(PR_NEWSGROUP_COMPONENT))



#define PR_QUOTA_WARNING_THRESHOLD              PROP_TAG(PT_LONG, pidAdminMin+0x91)
#define PR_QUOTA_SEND_THRESHOLD                 PROP_TAG(PT_LONG, pidAdminMin+0x92)
#define PR_QUOTA_RECEIVE_THRESHOLD              PROP_TAG(PT_LONG, pidAdminMin+0x93)



#define PR_FOLDER_FLAGS							PROP_TAG(PT_LONG, pidAdminMin+0x18)
#define PR_LAST_ACCESS_TIME						PROP_TAG(PT_SYSTIME, pidAdminMin+0x19)
#define PR_RESTRICTION_COUNT					PROP_TAG(PT_LONG, pidAdminMin+0x1A)
#define PR_CATEG_COUNT							PROP_TAG(PT_LONG, pidAdminMin+0x1B)
#define PR_CACHED_COLUMN_COUNT					PROP_TAG(PT_LONG, pidAdminMin+0x1C)
#define PR_NORMAL_MSG_W_ATTACH_COUNT			PROP_TAG(PT_LONG, pidAdminMin+0x1D)
#define PR_ASSOC_MSG_W_ATTACH_COUNT				PROP_TAG(PT_LONG, pidAdminMin+0x1E)
#define PR_RECIPIENT_ON_NORMAL_MSG_COUNT		PROP_TAG(PT_LONG, pidAdminMin+0x1F)
#define PR_RECIPIENT_ON_ASSOC_MSG_COUNT			PROP_TAG(PT_LONG, pidAdminMin+0x20)
#define PR_ATTACH_ON_NORMAL_MSG_COUNT			PROP_TAG(PT_LONG, pidAdminMin+0x21)
#define PR_ATTACH_ON_ASSOC_MSG_COUNT			PROP_TAG(PT_LONG, pidAdminMin+0x22)
#define PR_NORMAL_MESSAGE_SIZE					PROP_TAG(PT_LONG, pidAdminMin+0x23)
#define PR_NORMAL_MESSAGE_SIZE_EXTENDED			PROP_TAG(PT_I8, pidAdminMin+0x23)
#define PR_ASSOC_MESSAGE_SIZE					PROP_TAG(PT_LONG, pidAdminMin+0x24)
#define PR_ASSOC_MESSAGE_SIZE_EXTENDED			PROP_TAG(PT_I8, pidAdminMin+0x24)
#define PR_FOLDER_PATHNAME						PROP_TAG(PT_TSTRING, pidAdminMin+0x25)
#define PR_OWNER_COUNT							PROP_TAG(PT_LONG, pidAdminMin+0x26)
#define PR_CONTACT_COUNT						PROP_TAG(PT_LONG, pidAdminMin+0x27)


#define PR_PF_OVER_HARD_QUOTA_LIMIT				PROP_TAG(PT_LONG, pidAdminMin+0x91)

#define PR_PF_MSG_SIZE_LIMIT					PROP_TAG(PT_LONG, pidAdminMin+0x92)



#define PR_PF_DISALLOW_MDB_WIDE_EXPIRY			PROP_TAG(PT_BOOLEAN, pidAdminMin+0x93)


#define PR_LOCALE_ID							PROP_TAG(PT_LONG, pidAdminMin+0x11)
#define PR_CODE_PAGE_ID							PROP_TAG(PT_LONG, pidAdminMin+0x33)
#define PR_SORT_LOCALE_ID						PROP_TAG(PT_LONG, pidAdminMin+0x75)


#define PR_MESSAGE_SIZE_EXTENDED				PROP_TAG(PT_I8, PROP_ID(PR_MESSAGE_SIZE))


#define MDB_FOLDER_IPM					0x1
#define MDB_FOLDER_SEARCH				0x2
#define MDB_FOLDER_NORMAL				0x4
#define MDB_FOLDER_RULES				0x8


#define MDB_NON_IPM						0x10
#define MDB_IPM							0x20


#define MDB_LIMIT_BELOW					0x1
#define MDB_LIMIT_ISSUE_WARNING			0x2
#define MDB_LIMIT_PROHIBIT_SEND			0x4
#define MDB_LIMIT_NO_CHECK				0x8
#define MDB_LIMIT_DISABLED				0x10


#define MDB_QUOTA_NOQUOTA				0xFFFFFFFF















#define TRANSFER_COPYTO			1
#define TRANSFER_COPYPROPS		2
#define TRANSFER_COPYMESSAGES	3
#define TRANSFER_COPYFOLDER		4


#define EXCHANGE_IEXCHANGEFASTTRANSFER_METHODS(IPURE)			\
	MAPIMETHOD(Config)											\
		(THIS_	ULONG				ulFlags,					\
				ULONG				ulTransferMethod) IPURE;	\
	MAPIMETHOD(TransferBuffer)									\
		(THIS_	ULONG				cb,							\
				LPBYTE				lpb,						\
				ULONG				*lpcbProcessed) IPURE;		\
	STDMETHOD_(BOOL, IsInterfaceOk)								\
		(THIS_	ULONG				ulTransferMethod,			\
				REFIID				refiid,						\
				LPSPropTagArray		lpptagList,					\
				ULONG				ulFlags) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeFastTransfer
DECLARE_MAPI_INTERFACE_(IExchangeFastTransfer, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEFASTTRANSFER_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeFastTransfer, LPEXCHANGEFASTTRANSFER);











#define EXCHANGE_IEXCHANGEEXPORTCHANGES_METHODS(IPURE)		\
	MAPIMETHOD(GetLastError)								\
		(THIS_	HRESULT				hResult,				\
				ULONG				ulFlags,				\
				LPMAPIERROR FAR *	lppMAPIError) IPURE;	\
	MAPIMETHOD(Config)										\
		(THIS_	LPSTREAM			lpStream,				\
				ULONG				ulFlags,				\
				LPUNKNOWN			lpUnk,					\
				LPSRestriction		lpRestriction,			\
				LPSPropTagArray		lpIncludeProps,			\
				LPSPropTagArray		lpExcludeProps,			\
				ULONG				ulBufferSize) IPURE;	\
	MAPIMETHOD(Synchronize)									\
		(THIS_	ULONG FAR *			lpulSteps,				\
				ULONG FAR *			lpulProgress) IPURE;	\
	MAPIMETHOD(UpdateState)									\
		(THIS_	LPSTREAM			lpStream) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeExportChanges
DECLARE_MAPI_INTERFACE_(IExchangeExportChanges, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEEXPORTCHANGES_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeExportChanges, LPEXCHANGEEXPORTCHANGES);










#define EXCHANGE_IEXCHANGEEXPORTCHANGES2_METHODS(IPURE)		\
	MAPIMETHOD(ConfigForConversionStream)						\
		(THIS_	LPSTREAM			lpStream,				\
				ULONG				ulFlags,				\
				LPUNKNOWN			lpUnk,					\
				LPSRestriction		lpRestriction,			\
				ULONG				cValuesConversion,			\
				LPSPropValue		lpPropArrayConversion,		\
				ULONG				ulBufferSize) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeExportChanges2
DECLARE_MAPI_INTERFACE_(IExchangeExportChanges2, IExchangeExportChanges)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEEXPORTCHANGES_METHODS(PURE)
	EXCHANGE_IEXCHANGEEXPORTCHANGES2_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeExportChanges2, LPEXCHANGEEXPORTCHANGES2);










#define EXCHANGE_IEXCHANGEEXPORTCHANGES3_METHODS(IPURE)		\
	MAPIMETHOD(ConfigForSelectiveSync)						\
		(THIS_	LPSTREAM			lpStream,				\
				ULONG				ulFlags,				\
				LPUNKNOWN			lpUnk,					\
				LPENTRYLIST			lpMsgList,				\
				LPSRestriction		lpRestriction,			\
				LPSPropTagArray		lpIncludeProps,			\
				LPSPropTagArray		lpExcludeProps,			\
				ULONG				ulBufferSize) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeExportChanges3
DECLARE_MAPI_INTERFACE_(IExchangeExportChanges3, IExchangeExportChanges2)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEEXPORTCHANGES_METHODS(PURE)
	EXCHANGE_IEXCHANGEEXPORTCHANGES2_METHODS(PURE)
	EXCHANGE_IEXCHANGEEXPORTCHANGES3_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeExportChanges3, LPEXCHANGEEXPORTCHANGES3);

typedef struct _ReadState
{
	ULONG		cbSourceKey;
	BYTE	*	pbSourceKey;
	ULONG		ulFlags;
} READSTATE, *LPREADSTATE;










#define EXCHANGE_IEXCHANGEIMPORTCONTENTSCHANGES_METHODS(IPURE)		\
	MAPIMETHOD(GetLastError)										\
		(THIS_	HRESULT				hResult,						\
				ULONG				ulFlags,						\
				LPMAPIERROR FAR *	lppMAPIError) IPURE;			\
	MAPIMETHOD(Config)												\
		(THIS_	LPSTREAM				lpStream,					\
				ULONG					ulFlags) IPURE;				\
	MAPIMETHOD(UpdateState)											\
		(THIS_	LPSTREAM				lpStream) IPURE;			\
	MAPIMETHOD(ImportMessageChange)									\
		(THIS_	ULONG					cpvalChanges,				\
				LPSPropValue			ppvalChanges,				\
				ULONG					ulFlags,					\
				LPMESSAGE				*lppmessage) IPURE;			\
	MAPIMETHOD(ImportMessageDeletion)								\
		(THIS_	ULONG					ulFlags,					\
				LPENTRYLIST				lpSrcEntryList) IPURE;		\
	MAPIMETHOD(ImportPerUserReadStateChange)						\
		(THIS_	ULONG					cElements,					\
				LPREADSTATE				lpReadState) IPURE;			\
	MAPIMETHOD(ImportMessageMove)									\
		(THIS_	ULONG					cbSourceKeySrcFolder,		\
				BYTE FAR *				pbSourceKeySrcFolder,		\
				ULONG					cbSourceKeySrcMessage,		\
				BYTE FAR *				pbSourceKeySrcMessage,		\
				ULONG					cbPCLMessage,				\
				BYTE FAR *				pbPCLMessage,				\
				ULONG					cbSourceKeyDestMessage,		\
				BYTE FAR *				pbSourceKeyDestMessage,		\
				ULONG					cbChangeNumDestMessage,		\
				BYTE FAR *				pbChangeNumDestMessage) IPURE;


#undef		 INTERFACE
#define		 INTERFACE	IExchangeImportContentsChanges
DECLARE_MAPI_INTERFACE_(IExchangeImportContentsChanges, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEIMPORTCONTENTSCHANGES_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeImportContentsChanges,
						   LPEXCHANGEIMPORTCONTENTSCHANGES);












#define EXCHANGE_IEXCHANGEIMPORTCONTENTSCHANGES2_METHODS(IPURE)		\
	MAPIMETHOD(ConfigForConversionStream)								\
		(THIS_	LPSTREAM				lpStream,					\
				ULONG					ulFlags,					\
				ULONG					cValuesConversion,				\
				LPSPropValue			lpPropArrayConversion) IPURE;	\
	MAPIMETHOD(ImportMessageChangeAsAStream)						\
		(THIS_	ULONG					cpvalChanges,				\
				LPSPropValue			ppvalChanges,				\
				ULONG					ulFlags,					\
				LPSTREAM				*lppstream) IPURE;			\


#undef		 INTERFACE
#define		 INTERFACE	IExchangeImportContentsChanges2
DECLARE_MAPI_INTERFACE_(IExchangeImportContentsChanges2, IExchangeImportContentsChanges)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEIMPORTCONTENTSCHANGES_METHODS(PURE)
	EXCHANGE_IEXCHANGEIMPORTCONTENTSCHANGES2_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeImportContentsChanges2,
						   LPEXCHANGEIMPORTCONTENTSCHANGES2);









#define EXCHANGE_IEXCHANGEIMPORTHIERARCHYCHANGES_METHODS(IPURE)		\
	MAPIMETHOD(GetLastError)										\
		(THIS_	HRESULT				hResult,						\
				ULONG				ulFlags,						\
				LPMAPIERROR FAR *	lppMAPIError) IPURE;			\
	MAPIMETHOD(Config)												\
		(THIS_	LPSTREAM				lpStream,					\
				ULONG					ulFlags) IPURE;				\
	MAPIMETHOD(UpdateState)											\
		(THIS_	LPSTREAM				lpStream) IPURE;			\
	MAPIMETHOD(ImportFolderChange)									\
		(THIS_	ULONG						cpvalChanges,			\
				LPSPropValue				ppvalChanges) IPURE;	\
	MAPIMETHOD(ImportFolderDeletion)								\
		(THIS_	ULONG						ulFlags,				\
				LPENTRYLIST					lpSrcEntryList) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeImportHierarchyChanges
DECLARE_MAPI_INTERFACE_(IExchangeImportHierarchyChanges, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEIMPORTHIERARCHYCHANGES_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeImportHierarchyChanges,
						   LPEXCHANGEIMPORTHIERARCHYCHANGES);

#define		ulHierChanged		(0x01)

#define EXCHANGE_IEXCHANGECHANGEADVISESINK_METHODS(IPURE)			\
	MAPIMETHOD_(ULONG, OnNotify)									\
		(THIS_	ULONG						ulFlags,				\
				LPENTRYLIST					lpEntryList) IPURE;		\

#undef		 INTERFACE
#define		 INTERFACE	IExchangeChangeAdviseSink
DECLARE_MAPI_INTERFACE_(IExchangeChangeAdviseSink, IUnknown)
{
	BEGIN_INTERFACE
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGECHANGEADVISESINK_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeChangeAdviseSink,
						   LPEXCHANGECHANGEADVISESINK);

#define EXCHANGE_IEXCHANGECHANGEADVISOR_METHODS(IPURE)				\
	MAPIMETHOD(GetLastError)										\
		(THIS_	HRESULT				hResult,						\
				ULONG				ulFlags,						\
				LPMAPIERROR FAR *	lppMAPIError) IPURE;			\
	MAPIMETHOD(Config)												\
		(THIS_	LPSTREAM					lpStream,				\
				LPGUID						lpGUID,					\
				LPEXCHANGECHANGEADVISESINK	lpAdviseSink,			\
				ULONG						ulFlags) IPURE;			\
	MAPIMETHOD(UpdateState)											\
		(THIS_	LPSTREAM			lpStream) IPURE;				\
	MAPIMETHOD(AddKeys)												\
		(THIS_	LPENTRYLIST			lpEntryList) IPURE;				\
	MAPIMETHOD(RemoveKeys)											\
		(THIS_	LPENTRYLIST			lpEntryList) IPURE;

#undef		 INTERFACE
#define		 INTERFACE	IExchangeChangeAdvisor
DECLARE_MAPI_INTERFACE_(IExchangeChangeAdvisor, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGECHANGEADVISOR_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeChangeAdvisor,
						   LPEXCHANGECHANGEADVISOR);









#define EXCHANGE_IEXCHANGEBADITEMCALLBACK_METHODS(IPURE)	\
	MAPIMETHOD(BadItem)										\
		(THIS_	HRESULT			hResult,					\
	 	    	ULONG			ulFlags,					\
				LPWSTR			lpwszFolderName,			\
				LPSBinary		lpsbFolderEid,				\
				ULONG			cValues,					\
	 	    	LPSPropValue	lpPropArray) IPURE;

#undef  INTERFACE
#define INTERFACE  IExchangeBadItemCallback
DECLARE_MAPI_INTERFACE_(IExchangeBadItemCallback, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEBADITEMCALLBACK_METHODS(PURE)
};
#undef  IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeBadItemCallback,
						   LPEXCHANGEBADITEMCALLBACK);









#define EXCHANGE_IEXCHANGEMOVEUSERPROGRESS_METHODS(IPURE)	\
	MAPIMETHOD(NextFolder)									\
		(THIS_	ULONG			ulFlags,					\
				LPWSTR			lpwszFolderName) IPURE;		\
	MAPIMETHOD(Progress)									\
		(THIS_	ULONG			ulFlags,					\
				ULONG			ulCount,					\
				ULONG			ulTotal) IPURE;				\
	MAPIMETHOD(Restart)										\
		(THIS_	ULONG			ulFlags) IPURE;				\

#undef  INTERFACE
#define INTERFACE  IExchangeMoveUserProgress
DECLARE_MAPI_INTERFACE_(IExchangeMoveUserProgress, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEMOVEUSERPROGRESS_METHODS(PURE)
};
#undef  IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeMoveUserProgress,
						   LPEXCHANGEMOVEUSERPROGRESS);




#define MAPI_EXTENDEDCALLBACKS	((ULONG) 0x00000400)








#define MAKE_SYNC_E(err)	(MAKE_SCODE(SEVERITY_ERROR, FACILITY_ITF, err))
#define MAKE_SYNC_W(warn)	(MAKE_SCODE(SEVERITY_SUCCESS, FACILITY_ITF, warn))

#define SYNC_E_UNKNOWN_FLAGS			MAPI_E_UNKNOWN_FLAGS
#define SYNC_E_INVALID_PARAMETER		E_INVALIDARG
#define SYNC_E_ERROR					E_FAIL
#define SYNC_E_OBJECT_DELETED			MAKE_SYNC_E(0x800)
#define SYNC_E_IGNORE					MAKE_SYNC_E(0x801)
#define SYNC_E_CONFLICT					MAKE_SYNC_E(0x802)
#define SYNC_E_NO_PARENT				MAKE_SYNC_E(0x803)
#define SYNC_E_CYCLE					MAKE_SYNC_E(0x804)
#define SYNC_E_UNSYNCHRONIZED			MAKE_SYNC_E(0x805)

#define SYNC_W_PROGRESS					MAKE_SYNC_W(0x820)
#define SYNC_W_CLIENT_CHANGE_NEWER		MAKE_SYNC_W(0x821)







#define SYNC_UNICODE				0x01
#define SYNC_NO_DELETIONS			0x02
#define SYNC_NO_SOFT_DELETIONS		0x04
#define SYNC_READ_STATE				0x08
#define SYNC_ASSOCIATED				0x10
#define SYNC_NORMAL					0x20
#define SYNC_NO_CONFLICTS			0x40
#define SYNC_ONLY_SPECIFIED_PROPS	0x80
#define SYNC_NO_FOREIGN_KEYS		0x100
#define SYNC_LIMITED_IMESSAGE		0x200
#define SYNC_CATCHUP				0x400
#define SYNC_NEW_MESSAGE			0x800	
#define SYNC_MSG_SELECTIVE			0x1000	
#define SYNC_BEST_BODY				0x2000
#define SYNC_IGNORE_SPECIFIED_ON_ASSOCIATED 0x4000
#define SYNC_PROGRESS_MODE			0x8000	
#define SYNC_FXRECOVERMODE			0x10000
#define SYNC_DEFER_CONFIG			0x20000
#define SYNC_FORCE_UNICODE			0x40000	







#define SYNC_SOFT_DELETE			0x01
#define SYNC_EXPIRY					0x02







#define SYNC_READ					0x01







#define MESSAGE_BEST_BODY			0x10
#define MESSAGE_SEND_ENTRYID		0x20







#define SUPRESS_NOTIFICATIONS_ON_MY_ACTIONS 0x01000













#define EXCHANGE_IEXCHANGEFAVORITES_METHODS(IPURE)						\
	MAPIMETHOD(GetLastError)											\
		(THIS_	HRESULT						hResult,					\
				ULONG						ulFlags,					\
				LPMAPIERROR FAR *			lppMAPIError) IPURE;		\
	MAPIMETHOD(AddFavorites)											\
		(THIS_	LPENTRYLIST					lpEntryList) IPURE;			\
	MAPIMETHOD(DelFavorites)											\
		(THIS_	LPENTRYLIST					lpEntryList) IPURE;			\

#undef		 INTERFACE
#define		 INTERFACE	IExchangeFavorites
DECLARE_MAPI_INTERFACE_(IExchangeFavorites, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEFAVORITES_METHODS(PURE)
};

DECLARE_MAPI_INTERFACE_PTR(IExchangeFavorites,	LPEXCHANGEFAVORITES);








#define PR_AUTO_ADD_NEW_SUBS			PROP_TAG(PT_BOOLEAN, pidExchangeNonXmitReservedMin+0x5)
#define PR_NEW_SUBS_GET_AUTO_ADD		PROP_TAG(PT_BOOLEAN, pidExchangeNonXmitReservedMin+0x6)






#define PR_OFFLINE_FLAGS				PROP_TAG(PT_LONG, pidFolderMin+0x5)
#define PR_SYNCHRONIZE_FLAGS			PROP_TAG(PT_LONG, pidExchangeNonXmitReservedMin+0x4)








#define OF_AVAILABLE_OFFLINE					((ULONG) 0x00000001)
#define OF_FORCE								((ULONG) 0x80000000)

#define SF_DISABLE_STARTUP_SYNC					((ULONG) 0x00000001)









#define EXCHANGE_IEXCHANGEMESSAGECONVERSION_METHODS(IPURE)					\
	MAPIMETHOD(OpenStream)										\
		(THIS_	ULONG						cValues,			\
				LPSPropValue				lpPropArray,		\
				LPSTREAM FAR *				lppStream) IPURE;
#undef		 INTERFACE
#define		 INTERFACE	IExchangeMessageConversion
DECLARE_MAPI_INTERFACE_(IExchangeMessageConversion, IUnknown)
{
	MAPI_IUNKNOWN_METHODS(PURE)
	EXCHANGE_IEXCHANGEMESSAGECONVERSION_METHODS(PURE)
};
#undef	IMPL
#define IMPL

DECLARE_MAPI_INTERFACE_PTR(IExchangeMessageConversion, LPEXCHANGEMESSAGECONVERSION);

#define PR_MESSAGE_SITE_NAME				PROP_TAG(PT_TSTRING, pidExchangeNonXmitReservedMin+0x7)
#define PR_MESSAGE_SITE_NAME_A				PROP_TAG(PT_STRING8, pidExchangeNonXmitReservedMin+0x7)
#define PR_MESSAGE_SITE_NAME_W				PROP_TAG(PT_UNICODE, pidExchangeNonXmitReservedMin+0x7)

#define PR_MESSAGE_PROCESSED				PROP_TAG(PT_BOOLEAN, pidExchangeNonXmitReservedMin+0x8)

#define PR_MSG_BODY_ID						PROP_TAG(PT_LONG, pidExchangeXmitReservedMin-0x03)


#define PR_BILATERAL_INFO					PROP_TAG(PT_BINARY, pidExchangeXmitReservedMin-0x04)
#define PR_DL_REPORT_FLAGS					PROP_TAG(PT_LONG, pidExchangeXmitReservedMin-0x05)

#define PRIV_DL_HIDE_MEMBERS	0x00000001
#define PRIV_DL_REPORT_TO_ORIG	0x00000002
#define PRIV_DL_REPORT_TO_OWNER 0x00000004
#define PRIV_DL_ALLOW_OOF		0x00000008









#define PR_ABSTRACT							PROP_TAG(PT_TSTRING, pidExchangeXmitReservedMin-0x06)
#define PR_ABSTRACT_A						PROP_TAG(PT_STRING8, pidExchangeXmitReservedMin-0x06)
#define PR_ABSTRACT_W						PROP_TAG(PT_UNICODE, pidExchangeXmitReservedMin-0x06)

#define PR_PREVIEW							PROP_TAG(PT_TSTRING, pidExchangeXmitReservedMin-0x07)
#define PR_PREVIEW_A						PROP_TAG(PT_STRING8, pidExchangeXmitReservedMin-0x07)
#define PR_PREVIEW_W						PROP_TAG(PT_UNICODE, pidExchangeXmitReservedMin-0x07)

#define PR_PREVIEW_UNREAD					PROP_TAG(PT_TSTRING, pidExchangeXmitReservedMin-0x08)
#define PR_PREVIEW_UNREAD_A					PROP_TAG(PT_STRING8, pidExchangeXmitReservedMin-0x08)
#define PR_PREVIEW_UNREAD_W					PROP_TAG(PT_UNICODE, pidExchangeXmitReservedMin-0x08)




#define PR_DISABLE_FULL_FIDELITY			PROP_TAG(PT_BOOLEAN, pidRenMsgFldMin+0x72)



#define PR_ATTR_HIDDEN						PROP_TAG(PT_BOOLEAN, pidRenMsgFldMin+0x74)
#define PR_ATTR_SYSTEM						PROP_TAG(PT_BOOLEAN, pidRenMsgFldMin+0x75)
#define PR_ATTR_READONLY					PROP_TAG(PT_BOOLEAN, pidRenMsgFldMin+0x76)


#define PR_READ								PROP_TAG(PT_BOOLEAN, pidStoreNonTransMin+0x29)



#define PR_ADMIN_SECURITY_DESCRIPTOR			PROP_TAG(PT_BINARY, 0x3d21)



#define PR_WIN32_SECURITY_DESCRIPTOR			PROP_TAG(PT_BINARY, 0x3d22)





#define PR_NON_WIN32_ACL						PROP_TAG(PT_BOOLEAN, 0x3d23)




#define PR_ITEM_LEVEL_ACL						PROP_TAG(PT_BOOLEAN, 0x3d24)

#define PR_DAV_TRANSFER_SECURITY_DESCRIPTOR		PROP_TAG(PT_BINARY, 0x0E84)


#define PR_NT_SECURITY_DESCRIPTOR_AS_XML			PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x2A)
#define	 PR_NT_SECURITY_DESCRIPTOR_AS_XML_A			PROP_TAG(PT_STRING8, pidStoreNonTransMin+0x2A)
#define	 PR_NT_SECURITY_DESCRIPTOR_AS_XML_W			PROP_TAG(PT_UNICODE, pidStoreNonTransMin+0x2A)
#define PR_ADMIN_SECURITY_DESCRIPTOR_AS_XML			PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x2B)
#define PR_ADMIN_SECURITY_DESCRIPTOR_AS_XML_A		PROP_TAG(PT_STRING8, pidStoreNonTransMin+0x2B)
#define PR_ADMIN_SECURITY_DESCRIPTOR_AS_XML_W	PROP_TAG(PT_UNICODE, pidStoreNonTransMin+0x2B)







#define PR_OWA_URL								PROP_TAG (PT_STRING8, pidRenMsgFldMin+0x71)




#define PR_STORE_SLOWLINK						PROP_TAG(PT_BOOLEAN, 0x7c0a)





#if defined(WIN32) && !defined(MAC)
#define SZ_HPC_V2	"Software\\Microsoft\\Windows CE Services"
#define SZ_HPC_V2_MAJOR "MajorVersion"	
#define SZ_HPC_V2_MINOR "MinorVersion"	

#define SZ_HPC_V1	"Software\\Microsoft\\Pegasus"
#define SZ_HPC_V1_MAJOR "MajorVersion"	
#define SZ_HPC_V1_MINOR "MinorVersion"	
#define SZ_HPC_V1_0		"InstalledDir"	

#define SZ_OUTL_OST_OPTIONS "Software\\Microsoft\\Office\\8.0\\Outlook\\OST"
#define SZ_NO_OST "NoOST"
#define NO_OST_FLAG_ALLOWED		0	
#define NO_OST_FLAG_CACHE_ONLY	1	
#define NO_OST_FLAG_NOT_ALLOWED 2	
#define NO_OST_FLAG_NO_CACHE	3	
#define NO_OST_DEFAULT			NO_OST_FLAG_ALLOWED
#endif








#define PR_SYNCEVENT_SUPPRESS_GUID				PROP_TAG( PT_BINARY,	0x3880 )















































 
 
#define PR_LOCK_BRANCH_ID						PROP_TAG( PT_I8,		0x3800 )
#define PR_LOCK_RESOURCE_FID					PROP_TAG( PT_I8,		0x3801 )
#define PR_LOCK_RESOURCE_DID					PROP_TAG( PT_I8,		0x3802 )
#define PR_LOCK_RESOURCE_VID					PROP_TAG( PT_I8,		0x3803 )
#define PR_LOCK_ENLISTMENT_CONTEXT				PROP_TAG( PT_BINARY,	0x3804 )
#define PR_LOCK_TYPE							PROP_TAG( PT_SHORT,		0x3805 )
#define PR_LOCK_SCOPE							PROP_TAG( PT_SHORT,		0x3806 )
#define PR_LOCK_TRANSIENT_ID					PROP_TAG( PT_BINARY,	0x3807 )
#define PR_LOCK_DEPTH							PROP_TAG( PT_LONG,		0x3808 )
#define PR_LOCK_TIMEOUT							PROP_TAG( PT_LONG,		0x3809 )
#define PR_LOCK_EXPIRY_TIME						PROP_TAG( PT_SYSTIME,	0x380a )
#define PR_LOCK_GLID							PROP_TAG( PT_BINARY,	0x380b )
#define PR_LOCK_NULL_URL_W						PROP_TAG( PT_UNICODE,	0x380c )




#define LOCK_NON_PERSISTENT							0x00000001
#define LOCK_BLOCKING_MID_LOCK						0x00000002
#define LOCK_NULL_RESOURCE							0x00000004
#define LOCK_READ_ACCESS_CHECK_ONLY					0x00000008
#define LOCK_WRITE_THROUGH_GOP						0x00010000

#define LOCK_RESERVED								0x80000000




#define UNLOCK_CHECKIN_ABORT						0x00000001
#define UNLOCK_CHECKIN_KEEP_LOCKED					0x00000002
#define UNLOCK_BLOCKING_MID_LOCK_ALL				0x00000004
#define UNLOCK_BLOCKING_MID_LOCK_LOGON_ONLY			0x00000008
#define UNLOCK_NULL_RESOURCE						0x00000010
#define UNLOCK_WRITE_THROUGH_GOP					0x00010000




#define wNonVersionedFolder				((WORD)0x0000)
#define wVersionedFolderSimple			((WORD)0x0001)
#define wVersionedFolderAuto			((WORD)0x0002)	




#define fVersionedDelete		((ULONG)0x01)
#define fVersionedUnDelete		((ULONG)0x02)
#define fVersionedPin			((ULONG)0x04)
#define fVersionedUnPin			((ULONG)0x08)
#define fVersionedMoveIn		((ULONG)0x10)
#define fVersionedMoveOut		((ULONG)0x20)








#define pidLISMsgFolderPropMin		pidLocalStoreInternalMin+0xa0						
#define pidLISMsgFolderPropMax		pidLocalStoreInternalMin+0xc0						

#define pidLISErrorCodeMin			pidLISMsgFolderPropMin+0xa							
#define pidLISErrorCodeMax			pidLISMsgFolderPropMin+0x10							

#define pidLISInterfacePropMin		pidLocalStoreInternalMin+0xd0						
#define pidLISInterfacePropMax		pidLocalStoreInternalMin+0xe0						

#define ptagLISSubfolders			PROP_TAG( PT_BOOLEAN,	pidLocalStoreInternalMin+0x0)
#define ptagLISUnreadCount			PROP_TAG( PT_LONG,		pidLocalStoreInternalMin+0x1)

#define ptagLISErrorCode			PROP_TAG( PT_LONG,		pidLISErrorCodeMin+0x0)		
#define ptagLISErrorItemType		PROP_TAG( PT_LONG,		pidLISErrorCodeMin+0x1)		
#define ptagLISErrorOperation		PROP_TAG( PT_LONG,		pidLISErrorCodeMin+0x2)		
#define ptagLISErrorItemUrl			PROP_TAG( PT_UNICODE,	pidLISErrorCodeMin+0x3)		
#define ptagLISErrorSourceUrl		PROP_TAG( PT_UNICODE,	pidLISErrorCodeMin+0x4)		
#define ptagLISModifiedPropertyList PROP_TAG( PT_UNICODE,	pidLISErrorCodeMin+0x5)		
#define ptagLISExtendedErrorinfo	PROP_TAG( PT_LONG,		pidLISErrorCodeMin+0x6)		


#define ptagLISErrorLogUrl			PROP_TAG( PT_UNICODE,	pidLocalStoreInternalMin+0x70)		








#define ptagSql						PROP_TAG(PT_UNICODE,	pidLISInterfacePropMin+0x0)
#define ptagSqlSelect				PROP_TAG(PT_UNICODE,	pidLISInterfacePropMin+0x1)
#define ptagSqlFrom					PROP_TAG(PT_UNICODE,	pidLISInterfacePropMin+0x2)
#define ptagSqlWhere				PROP_TAG(PT_UNICODE,	pidLISInterfacePropMin+0x3)
#define ptagSqlOrder				PROP_TAG(PT_UNICODE,	pidLISInterfacePropMin+0x4)
#define ptagSqlGroup				PROP_TAG(PT_UNICODE,	pidLISInterfacePropMin+0x5)

#define PR_RULE_SERVER_RULE_ID		PROP_TAG(PT_I8, pidLISMsgFolderPropMin+0x0)			



#define PR_FORCE_CLIENT_REFRESH		PROP_TAG(PT_BOOLEAN, pidLISMsgFolderPropMin+0x1)









#define PR_ANTIVIRUS_VENDOR				PROP_TAG(PT_STRING8,	pidStoreNonTransMin+0x45)	
#define PR_ANTIVIRUS_VERSION			PROP_TAG(PT_LONG,		pidStoreNonTransMin+0x46)	


#define PR_ANTIVIRUS_SCAN_STATUS		PROP_TAG(PT_LONG,		pidStoreNonTransMin+0x47)	



#define PR_ANTIVIRUS_SCAN_INFO			PROP_TAG(PT_STRING8,	pidStoreNonTransMin+0x48)	





#define ANTIVIRUS_SCAN_NO_VIRUS			0



#define ANTIVIRUS_SCAN_VIRUS_PRESENT	1



#define ANTIVIRUS_SCAN_VIRUS_CLEANED	2



#define ANTIVIRUS_SCAN_VIRUS_DELETED	3


#define PR_ADDR_TO					PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x57) 
#define PR_ADDR_TO_A				PROP_TAG(PT_STRING8, pidStoreNonTransMin+0x57)
#define PR_ADDR_TO_W				PROP_TAG(PT_UNICODE, pidStoreNonTransMin+0x57)


#define PR_ADDR_CC					PROP_TAG(PT_TSTRING, pidStoreNonTransMin+0x58) 
#define PR_ADDR_CC_A				PROP_TAG(PT_STRING8, pidStoreNonTransMin+0x58)
#define PR_ADDR_CC_W				PROP_TAG(PT_UNICODE, pidStoreNonTransMin+0x58)



#define ptagLISNewMail				PROP_TAG(PT_BOOLEAN, 0x65c5)

#endif	
