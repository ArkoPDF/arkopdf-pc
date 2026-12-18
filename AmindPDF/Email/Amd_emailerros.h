#pragma once
#include <string>

class EmailResult
{
public:
    EmailResult()
        :errorCode_(NoError)
        ,specificErrorCode_(0)
    {

    }
    enum ErrorCode
    {
        
        NoError,  
        UserCancelled,  
        GeneralFailure,  


        
        AsyncCreateThreadFailed,  
        AsyncSendingInProgress,  
        AgentInitFailed,  
        AgentProcessNotExists,  

        AttachmentError,  
		OpenAttachmentFailed,	

        ResolveNameError,  
        MapiV1InitFailed,  
        InvalidRecipient,  

    };
    virtual ~EmailResult()
    {
    }
    
    void setErrorCode(ErrorCode error) {errorCode_ = error;}
    
    ErrorCode errorCode() const {return errorCode_;}
    
	


    void setSpecificErrorCode(int error) {specificErrorCode_ = error;}
    
	


    int specificErrorCode() const {return specificErrorCode_;}
    
    void setSpecificErrorMessage(const std::wstring &errorMessage) 
    {specificErrorMessage_ = errorMessage;}
    
    std::wstring specificErrorMessage() const {return specificErrorMessage_;}
private:
    
    ErrorCode errorCode_;
    
    int specificErrorCode_;
    
    std::wstring specificErrorMessage_;

};