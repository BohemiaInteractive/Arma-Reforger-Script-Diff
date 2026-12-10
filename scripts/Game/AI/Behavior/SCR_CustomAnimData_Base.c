// Base for data needed in custom animations
[BaseContainerProps(configRoot: true)]
class SCR_CustomAnimDataConfig_Base
{
	[Attribute("", desc: "Animation data for the start animation")]
	ref SCR_CustomAnimData_Properties m_StartAnimation;
	
	[Attribute("", desc: "Animation data for the stop animation")]
	ref SCR_CustomAnimData_Properties m_StopSlowAnimation;
	
	[Attribute("", desc: "Animation data for the fast stop / abort animation")]
	ref SCR_CustomAnimData_Properties m_HardCancelAnimation;
	
	[Attribute("-1", desc: "Duration of the animation loop, -1 for infinite")]
	float m_fAnimationDuration;
}

//----------------------------------------------------------------
[BaseContainerProps(configRoot: true)]
class SCR_CustomAnimData_Properties
{
	const static string BINDING_NAME_NPC = "NPC";
	const static string BINDING_COMMAND_NAME = "CMD_Gestures";
	const static int DEFAULT_COMMAND_VALUE = -1;
	const static int DEFAULT_CONTROL_VARIABLE_VALUE = -1;
	
	[Attribute("", desc: "Animation graph name, *.agr file")]
	ResourceName m_sGraphName;
	
	[Attribute("", desc: "Animation instance name, *.asi file")]
	ResourceName m_sGraphInstanceName;
	
	[Attribute(BINDING_NAME_NPC , desc: "Graph binding name")]	
	string m_sGraphBindingName;
	
	[Attribute(BINDING_COMMAND_NAME, desc: "Animation type command name")]
	string m_sCommandName; 
	
	[Attribute(DEFAULT_COMMAND_VALUE.ToString(), desc: "Animation custom command value")]
	int m_iCommandValue; 
	
	[Attribute("", desc: "Animation control variable name")]
	string m_sControlVariableName;
	
	[Attribute(DEFAULT_CONTROL_VARIABLE_VALUE.ToString(), desc: "Animation control variable value")]
	int m_iControlVariableValue;
	
	[Attribute("0", desc: "Use root motion")]
	bool m_bAllowRootMotion;
	
	[Attribute(defvalue: "1", desc: "Allow Environment Exit, meaning the animation can get stopped by isSwimming or isFalling checks")]
	bool m_bAllowEnvironmentExit;

	[Attribute(defvalue: SCR_EAnimationItemID.NONE.ToString(), desc: "Id of the predefined item configuration which should be used during animation playback.\nConfiguration is stored in {911269C6C40E808B}Configs/Character/LoiterItemPresets.conf", uiwidget: UIWidgets.ComboBox, enumType: SCR_EAnimationItemID)]
	SCR_EAnimationItemID m_eItemPresetID;
	
	TAnimGraphCommand m_iCommandBindID = -1; 	// this is the ID that will return the Bind method of anim graph for command
	TAnimGraphCommand m_iControlVariableID = -1; // this is the ID that will return the Bind method of anim graph for control variable
	
	//------------------------------------------------------------------------------------------------
	bool IsDefault()
	{
		bool stringsEmpty =  m_sGraphName.IsEmpty() && m_sGraphInstanceName.IsEmpty() && m_sControlVariableName.IsEmpty();
		stringsEmpty = stringsEmpty && m_sGraphBindingName.IsEmpty() && m_sCommandName.IsEmpty();
		bool intsDefault = m_iCommandValue == DEFAULT_COMMAND_VALUE && m_iControlVariableValue == DEFAULT_CONTROL_VARIABLE_VALUE && m_iCommandBindID == -1 && m_iControlVariableID == -1 && m_eItemPresetID == SCR_EAnimationItemID.NONE; 

		return stringsEmpty && intsDefault && !m_bAllowRootMotion;
	}
}