[ComponentEditorProps(category: "GameScripted/Character", description: "Scripted character command handler", icon: HYBRID_COMPONENT_ICON)]
class SCR_CharacterCommandHandlerComponentClass : CharacterCommandHandlerComponentClass
{
}

class SCR_CharacterCommandHandlerComponent : CharacterCommandHandlerComponent
{
	//------------------------------------------------------------------------------------------------
	override bool HandleMelee(CharacterInputContext pInputCtx, float pDt, int pCurrentCommandID)
	{
		if (pInputCtx.GetMeleeAttack())
		{
			m_MeleeComponent.PerformAttack();
			GetCommandModifier_Melee().Attack();
			pInputCtx.SetMeleeAttack(false);
			return true;
		}

		if (m_MeleeComponent)
			m_MeleeComponent.Update(pDt);

		return GetCommandModifier_Melee().IsMeleeAttackTag();
	}
	
	//------------------------------------------------------------------------------------------------
	override event int SelectMeleeAnimationType()
	{
		return m_MeleeComponent.HasBayonet();
	}

	//------------------------------------------------------------------------------------------------
	//! \return
	ScriptInvokerInt GetOnCommandActivate()
	{
		if (!m_OnCommandActivate)
			m_OnCommandActivate = new ScriptInvokerInt();

		return m_OnCommandActivate;
	}

	//------------------------------------------------------------------------------------------------
	override void OnCommandActivate(int pCmdId)
	{
		if (m_OnCommandActivate)
			m_OnCommandActivate.Invoke(pCmdId);
		
		super.OnCommandActivate(pCmdId);
	}
	
	//------------------------------------------------------------------------------------------------
	//!
	void StartCommandLoitering(SCR_LoiterCustomAnimData customAnimData)
	{
		// A finished loiter command can still be the current command until the command handler replaces it
		bool isCmdRunning = (m_CmdLoiter && !m_CmdLoiter.IsLoiterCommandFinished());
		if (isCmdRunning)
			return;
		
		SCR_CharacterControllerComponent scrCharCtrl = SCR_CharacterControllerComponent.Cast(GetControllerComponent());
		if (!scrCharCtrl)
			return;

		if (!customAnimData.m_sCommandName.IsEmpty())
			customAnimData.m_iCommandBindID = m_CharacterAnimComp.BindCommand(customAnimData.m_sCommandName);
		
		if (!customAnimData.m_sControlVariableName.IsEmpty())
			customAnimData.m_iControlVariableID = m_CharacterAnimComp.BindVariableInt(customAnimData.m_sControlVariableName);
		
		m_CmdLoiter = new SCR_CharacterCommandLoiter(m_CharacterAnimComp, m_OwnerEntity, GetControllerComponent().GetInputContext(), scrCharCtrl.GetScrInputContext(), m_ScrStaticTable, this, customAnimData);
		m_CharacterAnimComp.SetCurrentCommand(m_CmdLoiter);
	}

	//------------------------------------------------------------------------------------------------
	protected SCR_CharacterCommandLoiter GetLoiterCommand()
	{
		AnimPhysCommandScripted currentCmdScripted = m_CharacterAnimComp.GetCommandScripted();
		if (!currentCmdScripted)
			return null;
		
		return SCR_CharacterCommandLoiter.Cast(currentCmdScripted);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Starts the loiter command when the loiter start input action is performed. A loiter command that has not
	//! finished yet is finished first, so this machine follows the owner even if it missed the finish.
	//! \param[in] customAnimData
	void PerformStartLoitering(SCR_LoiterCustomAnimData customAnimData)
	{
		if (m_CmdLoiter && !m_CmdLoiter.IsLoiterCommandFinished())
			m_CmdLoiter.PerformFinish();
		
		StartCommandLoitering(customAnimData);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Requests stopping the loiter. Only the owner can stop it, the stop is then performed on every machine through
	//! the loiter stop input action (see SCR_CharacterControllerComponent.StopLoitering).
	//! \param[in] terminateFast should be true when going into alerted or combat state.
	//! \param[in] customAnimData
	void StopLoitering(bool terminateFast, SCR_LoiterCustomAnimData customAnimData = null)
	{
		if (m_CharacterControllerComp)
			m_CharacterControllerComp.StopLoitering(terminateFast, customAnimData);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Stops the loiter command when the loiter stop input action is performed.
	//! \param[in] terminateFast
	//! \param[in] customAnimData
	void PerformStopLoitering(bool terminateFast, SCR_LoiterCustomAnimData customAnimData)
	{
		if (!m_CmdLoiter)
			return;
		
		// The items spawned for the start animation are local, keep them for the stop animation
		SCR_LoiterCustomAnimData startLoitering = m_CmdLoiter.GetLoiterCustomAnimData();
		if (customAnimData && startLoitering)
			customAnimData.SetItems(startLoitering.GetItems());
		
		m_CmdLoiter.StopLoitering(terminateFast, customAnimData : customAnimData);
	}
	
	//------------------------------------------------------------------------------------------------
	//! Finishes the loiter command when the loiter finish input action is performed.
	void PerformFinishLoitering()
	{
		if (m_CmdLoiter && !m_CmdLoiter.IsLoiterCommandFinished())
			m_CmdLoiter.PerformFinish();
	}
	
	//------------------------------------------------------------------------------------------------
	SCR_ScriptedCommandsStaticTable GetScriptedStaticTable()
	{
		return m_ScrStaticTable;
	}
	
	//------------------------------------------------------------------------------------------------
	//!
	//! \return
	bool IsLoitering()
	{
		return GetLoiterCommand() != null;
	}
	
	//------------------------------------------------------------------------------------------------
	//! \param[out] currentLoiterType
	//! \param[out] customAnimData used by currently played loitering animation
	//! \return true if character is playing loitering animation, otherwise false
	bool IsLoitering(out ELoiteringType currentLoiterType, out SCR_LoiterCustomAnimData customAnimData = null)
	{
		SCR_CharacterCommandLoiter currentLoiterCommand = GetLoiterCommand();
		if (!currentLoiterCommand)
			return false;

		SCR_ScriptedCharacterInputContext input = currentLoiterCommand.GetScriptedInputContext();
		if (!input)
			return false;

		currentLoiterType = input.m_iLoiteringType;
		customAnimData = input.m_CustomAnimData;
		return true;
	}

	//------------------------------------------------------------------------------------------------
	private void StartLoiteringRpl(SCR_ScriptedCharacterInputContext inputCtx)
	{
		m_CharacterControllerComp.SetScrInputContext(inputCtx);
		StartCommandLoitering(inputCtx.m_CustomAnimData);
	}
	
	//------------------------------------------------------------------------------------------------
	protected override bool OnRplSave(ScriptBitWriter writer)
	{
		if (!m_CmdLoiter || !IsLoitering() || m_CmdLoiter.IsLoiterCommandFinished() || !m_CmdLoiter.GetScriptedInputContext())
		{
			writer.WriteBool(false);
			return true;
		}
		
		writer.WriteBool(true);
		
		SCR_ScriptedCharacterInputContext inputCtx = m_CmdLoiter.GetScriptedInputContext();
		inputCtx.OnRplSave(writer);
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	protected override bool OnRplLoad(ScriptBitReader reader)
	{
		bool hasLoiterData;
		reader.ReadBool(hasLoiterData);
		if (!hasLoiterData)
			return true;
		
		SCR_ScriptedCharacterInputContext inputCtx = new SCR_ScriptedCharacterInputContext();
		inputCtx.OnRplLoad(reader);
		
		if (m_CharacterControllerComp)
			StartLoiteringRpl(inputCtx);
		else
			m_delayedLoiteringContext = inputCtx;
		
		return true;
	}
	
	//------------------------------------------------------------------------------------------------
	override protected void OnInit(IEntity owner)
	{
		super.OnInit(owner);

		m_MovementState 		= new CharacterMovementState();
		m_OwnerEntity 			= ChimeraCharacter.Cast(owner);
		m_CharacterAnimComp 	= CharacterAnimationComponent.Cast(m_OwnerEntity.FindComponent(CharacterAnimationComponent));
		m_MeleeComponent 		= SCR_MeleeComponent.Cast(m_OwnerEntity.FindComponent(SCR_MeleeComponent));
		m_WeaponManager 		= BaseWeaponManagerComponent.Cast(m_OwnerEntity.FindComponent(BaseWeaponManagerComponent));
		m_ScrStaticTable		= new SCR_ScriptedCommandsStaticTable();
		m_CharacterControllerComp = SCR_CharacterControllerComponent.Cast(m_OwnerEntity.GetCharacterController());
		if (m_delayedLoiteringContext && m_CharacterControllerComp)
		{
			StartLoiteringRpl(m_delayedLoiteringContext);
			m_delayedLoiteringContext = null;
		}
		
		if (!m_ScrStaticTable.Bind(m_CharacterAnimComp))
			Print("Failed to bind scripted static table (see class SCR_ScriptedCommandsStaticTable). This can be caused by missing animation commands, tags, or events in the animation graph.");
	}
	
	protected ChimeraCharacter 				m_OwnerEntity;
	protected ref CharacterMovementState 	m_MovementState;
	protected CharacterAnimationComponent	m_CharacterAnimComp;
	protected SCR_CharacterControllerComponent  m_CharacterControllerComp;
	protected SCR_MeleeComponent			m_MeleeComponent;
	protected BaseWeaponManagerComponent 	m_WeaponManager;
	protected ref SCR_ScriptedCommandsStaticTable	m_ScrStaticTable;
	protected ref SCR_ScriptedCharacterInputContext m_delayedLoiteringContext;
	protected ref SCR_CharacterCommandLoiter m_CmdLoiter;
	
	protected ref ScriptInvokerInt m_OnCommandActivate;
}
