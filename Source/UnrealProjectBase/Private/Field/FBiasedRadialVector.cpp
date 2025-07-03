#include "FBiasedRadialVector.h"
//
// void FBiasedRadialVector::Evaluate(FFieldContext& Context, TFieldArrayView<FVector>& Results) const
// {
// 	const int32 NumSamples = Context.SampleIndices.Num();
// 	for (int32 SampleIndex = 0; SampleIndex < NumSamples; SampleIndex++)
// 	{
// 		const FFieldContextIndex& Index = Context.SampleIndices[SampleIndex];
// 		{
// 			Results[Index.Result] = Magnitude * (Context.SamplePositions[Index.Sample] - Position).GetSafeNormal();
// 		}
// 	}
// }
