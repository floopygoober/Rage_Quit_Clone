#pragma once
#include "Field/FieldSystemNodes.h"

struct FBiasedRadialVector : FRadialVector
{
// public:
//
// 	FBiasedRadialVector(float MagnitudeIn = 1.f,
// 		FVector PositionIn = FVector(0, 0, 0),
// 		FVector BiasPointIn = FVector(0,0,0),
// 		float BiasStrengthIn = 0)
// 		: FRadialVector()
// 		, Magnitude(MagnitudeIn)
// 		, Position(PositionIn)
// 		, BiasPoint(BiasPointIn)
// 		, BiasStrength(BiasStrengthIn)
// 	{}
// 	
// 	virtual FFieldNodeBase * NewCopy() const override { return new FBiasedRadialVector(Magnitude,Position,BiasPoint,BiasStrength); }
// 	virtual ~FBiasedRadialVector() {}
//
// 	CHAOS_API virtual void Evaluate(FFieldContext&, TFieldArrayView<FVector>& Results) const override;
// 	CHAOS_API virtual bool operator==(const FFieldNodeBase& Node) override;
//
// 	/** Serialization API */
// 	virtual FFieldNodeBase::ESerializationType SerializationType() const override { return FFieldNodeBase::ESerializationType::FieldNode_FRadialVector; }
// 	CHAOS_API virtual void Serialize(FArchive& Ar) override;
//
// 	/** Count the number of offsets/params that will be used by the world physics field */
// 	CHAOS_API virtual void FillSetupCount(int32& NumOffsets, int32& NumParams) const override;
//
// 	/** Fill the offsets/params arrays that will be used by the world physics field */
// 	CHAOS_API virtual void FillSetupDatas(TArray<int32>& NodesOffsets, TArray<float>& NodesParams, const float CommandTime) const override;
//
// 	/** Evaluate the maximum magnitude of the field graph  */
// 	CHAOS_API virtual float EvalMaxMagnitude() const override;
//
// 	/** Compute the min/max spatial bounds of the field */
// 	CHAOS_API virtual void ComputeFieldBounds(FVector& MinBounds, FVector& MaxBounds, FVector& CenterPosition) const override;
//
// 	float Magnitude;
// 	FVector Position;
// 	FVector BiasPoint;
// 	float BiasStrength;
};
