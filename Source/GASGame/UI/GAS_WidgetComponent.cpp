// Aragain


#include "UI/GAS_WidgetComponent.h"
#include "Characters/GAS_BaseCharacter.h"
#include "AbilitySystem/GAS_AbilitySystemComponent.h"
#include "AbilitySystem/GAS_AttributeSet.h"
#include "UI/GAS_AttributeWidget.h"
#include "Blueprint/WidgetTree.h"

void UGAS_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();

	InitAbilitySystemData();
	if (!GASCharacter.IsValid()) return;

	if (!IsASCInitialized())
	{
		GASCharacter->OnASCInitialized.AddDynamic(this, &ThisClass::OnASCInitialized);
		return;
	}

	InitializeAttributeDelegate();
}

void UGAS_WidgetComponent::InitAbilitySystemData()
{
	GASCharacter = Cast<AGAS_BaseCharacter>(GetOwner());
	if (!GASCharacter.IsValid()) return;

	AttributeSet = Cast<UGAS_AttributeSet>(GASCharacter->GetAttributeSet());
	AbilitySystemComponent = Cast<UGAS_AbilitySystemComponent>(GASCharacter->GetAbilitySystemComponent());
}

bool UGAS_WidgetComponent::IsASCInitialized() const
{
	return AbilitySystemComponent.IsValid() && AttributeSet.IsValid();
}

void UGAS_WidgetComponent::InitializeAttributeDelegate()
{
	if (!AttributeSet->bAttributesInitialized)
	{
		AttributeSet->OnAttributesInitialized.AddDynamic(this, &ThisClass::BindToAttributeChanges);
	}
	else
	{
		BindToAttributeChanges();
	}
}

void UGAS_WidgetComponent::OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	AbilitySystemComponent = Cast<UGAS_AbilitySystemComponent>(ASC);
	AttributeSet = Cast<UGAS_AttributeSet>(AS);

	if (!IsASCInitialized()) return;
	InitializeAttributeDelegate();
}

void UGAS_WidgetComponent::BindToAttributeChanges()
{
	if (!IsValid(GetUserWidgetObject())) return;

	for (const TTuple< FGameplayAttribute, FGameplayAttribute>& Pair : AttributeMap)
	{
		BindWidgetToAttributeChanges(GetUserWidgetObject(), Pair);

		GetUserWidgetObject()->WidgetTree->ForEachWidget([this, &Pair](UWidget* ChildWidget)
			{
				BindWidgetToAttributeChanges(ChildWidget, Pair);
			}
		);
	}
}

void UGAS_WidgetComponent::BindWidgetToAttributeChanges(UWidget* WidgetObject, const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const
{
	UGAS_AttributeWidget* AttributeWidget = Cast<UGAS_AttributeWidget>(WidgetObject);
	if (!IsValid(AttributeWidget)) return;
	if (!AttributeWidget->MatchesAttribute(Pair)) return;

	AttributeWidget->OnAttributeChange(Pair, AttributeSet.Get());

	// Pair by value and weak widget pointer: the delegate can outlive both the map entry and the widget
	TWeakObjectPtr<UGAS_AttributeWidget> WeakWidget = AttributeWidget;
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Key).AddLambda([this, WeakWidget, Pair](const FOnAttributeChangeData& AttributeChangeData)
		{
			if (!WeakWidget.IsValid()) return;
			WeakWidget->OnAttributeChange(Pair, AttributeSet.Get());
		});
}