// Copyright (c) 2021 LootLocker

#include "GameAPI/LootLockerCatalogRequestHandler.h"
#include "JsonObjectConverter.h"
#include "LootLockerGameEndpoints.h"
#include "Utils/LootLockerUtilities.h"

FLootLockerInlinedCatalogEntry::FLootLockerInlinedCatalogEntry(const FLootLockerCatalogEntry& Entry, const FLootLockerListCatalogPricesResponse& CatalogListing)
{
	Created_at = Entry.Created_at;
	Entity_kind = Entry.Entity_kind;
	Entity_name = Entry.Entity_name;
	Entity_id = Entry.Entity_id;
	Listings = Entry.Listings;
	Prices = Entry.Prices;
	Catalog_listing_id = Entry.Catalog_listing_id;
	Purchasable = Entry.Purchasable;

	const FLootLockerItemDetailsKey& DetailsKey{
		Entry.Catalog_listing_id,
		Entry.Entity_id
	};
	switch (Entity_kind)
	{
	case ELootLockerCatalogEntryEntityKind::Asset:
	{
		if (CatalogListing.Asset_Details.Contains(DetailsKey)) 
		{
			this->AssetDetails = CatalogListing.Asset_Details.FindRef(DetailsKey);
		}
		else 
		{
			// Populate variants array with all asset variants that match the basic key if there's not a single asset detail that matches. Populate optionals list only if entry asset details has no single match (if statement).
			for (const auto& OptionalDetailPair : CatalogListing.Optional_Asset_Detail_Variants)
			{
				const FLootLockerAssetItemDetailsKey& OptionalKey = OptionalDetailPair.Key;
				if (OptionalKey.Catalog_listing_id.Equals(DetailsKey.Catalog_listing_id) &&
					OptionalKey.Item_id.Equals(DetailsKey.Item_id))
				{
					OptionalAssetDetailVariants.Add(OptionalDetailPair.Value);
				}
			}
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Currency:
	{
		if (CatalogListing.Currency_Details.Contains(DetailsKey)) 
		{
			this->CurrencyDetails = CatalogListing.Currency_Details.FindRef(DetailsKey);
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Progression_Points:
	{	
		if (CatalogListing.Progression_Point_Details.Contains(DetailsKey)) 
		{
			this->ProgressionPointDetails = CatalogListing.Progression_Point_Details.FindRef(DetailsKey);
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Progression_Reset:
	{
		if (CatalogListing.Progression_Reset_Details.Contains(DetailsKey)) 
		{
			this->ProgressionResetDetails = CatalogListing.Progression_Reset_Details.FindRef(DetailsKey);
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Item_Template:
	{
		if (CatalogListing.Item_Template_Details.Contains(DetailsKey))
		{
			this->ItemTemplateDetails = CatalogListing.Item_Template_Details.FindRef(DetailsKey);
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Group: 
	{

		if (!CatalogListing.Group_Details.Contains(DetailsKey))
			break;

		auto CatalogLevelGroup = CatalogListing.Group_Details.FindRef(DetailsKey);

		FLootLockerInlinedGroupDetails InlinedGroupDetails;

		InlinedGroupDetails.Name = CatalogLevelGroup.Name;
		InlinedGroupDetails.Description = CatalogLevelGroup.Description;
		InlinedGroupDetails.Metadata = CatalogLevelGroup.Metadata;
		InlinedGroupDetails.Id = CatalogLevelGroup.Id;
		InlinedGroupDetails.Associations = CatalogLevelGroup.Associations;
		InlinedGroupDetails.Catalog_listing_id = CatalogLevelGroup.Catalog_listing_id;

		TMap<FLootLockerAssetItemDetailsKey, bool> processedOptionalAssetDetails;
		for (const auto& association : CatalogLevelGroup.Associations)
		{
			const FLootLockerItemDetailsKey& GroupDetailsKey {
				association.Catalog_listing_id,
				association.Id
			};

			switch (association.Kind)
			{
			case ELootLockerCatalogEntryEntityKind::Asset:
			{
				if (CatalogListing.Asset_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.AssetDetails.Add(CatalogListing.Asset_Details.FindRef(GroupDetailsKey));
				}
				else
				{
					// Populate variants array with all asset variants that match the basic key if there's not a single asset detail that matches. 
					// Keep track of previously added basic keys so we don't add the same optionals multiple times for multiple associations with the same basic key.
					for (const auto& OptionalDetailPair : CatalogListing.Optional_Asset_Detail_Variants)
					{
						const FLootLockerAssetItemDetailsKey& OptionalKey = OptionalDetailPair.Key;
						if (!processedOptionalAssetDetails.Contains(OptionalKey) 
							&& OptionalKey.Catalog_listing_id.Equals(GroupDetailsKey.Catalog_listing_id)
							&& OptionalKey.Item_id.Equals(GroupDetailsKey.Item_id))
						{
							InlinedGroupDetails.AssetDetails.Add(OptionalDetailPair.Value);
							processedOptionalAssetDetails.Add(OptionalKey, true);
						}
					}
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Currency:
			{
				if (CatalogListing.Currency_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.CurrencyDetails.Add(CatalogListing.Currency_Details.FindRef(GroupDetailsKey));
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Progression_Points:
			{
				if (CatalogListing.Progression_Point_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.ProgressionPointDetails.Add(CatalogListing.Progression_Point_Details.FindRef(GroupDetailsKey));
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Progression_Reset:
			{
				if (CatalogListing.Progression_Reset_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.ProgressionResetDetails.Add(CatalogListing.Progression_Reset_Details.FindRef(GroupDetailsKey));
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Item_Template:
			{
				if (CatalogListing.Item_Template_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.ItemTemplateDetails.Add(CatalogListing.Item_Template_Details.FindRef(GroupDetailsKey));
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Group:
			default:
				break;
			}
		}

		this->GroupDetails = InlinedGroupDetails;
	}
		break;
	default:
		break;
	}

}


FLootLockerInlinedCatalogEntry::FLootLockerInlinedCatalogEntry(const FLootLockerCatalogEntry& Entry, const FLootLockerListCatalogPricesV2Response& CatalogListing)
{
	Created_at = Entry.Created_at;
	Entity_kind = Entry.Entity_kind;
	Entity_name = Entry.Entity_name;
	Entity_id = Entry.Entity_id;
	Listings = Entry.Listings;
	Prices = Entry.Prices;
	Catalog_listing_id = Entry.Catalog_listing_id;
	Purchasable = Entry.Purchasable;

	const FLootLockerItemDetailsKey& DetailsKey{
		Entry.Catalog_listing_id,
		Entry.Entity_id
	};
	switch (Entity_kind)
	{
	case ELootLockerCatalogEntryEntityKind::Asset:
	{
		if (CatalogListing.Asset_Details.Contains(DetailsKey)) 
		{
			this->AssetDetails = CatalogListing.Asset_Details.FindRef(DetailsKey);
		}
		else 
		{
			// Populate variants array with all asset variants that match the basic key if there's not a single asset detail that matches. Populate optionals list only if entry asset details has no single match (if statement).
			for (const auto& OptionalDetailPair : CatalogListing.Optional_Asset_Detail_Variants)
			{
				const FLootLockerAssetItemDetailsKey& OptionalKey = OptionalDetailPair.Key;
				if (OptionalKey.Catalog_listing_id.Equals(DetailsKey.Catalog_listing_id) &&
					OptionalKey.Item_id.Equals(DetailsKey.Item_id))
				{
					OptionalAssetDetailVariants.Add(OptionalDetailPair.Value);
				}
			}
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Currency:
	{
		if (CatalogListing.Currency_Details.Contains(DetailsKey)) 
		{
			this->CurrencyDetails = CatalogListing.Currency_Details.FindRef(DetailsKey);
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Progression_Points:
	{	
		if (CatalogListing.Progression_Point_Details.Contains(DetailsKey)) 
		{
			this->ProgressionPointDetails = CatalogListing.Progression_Point_Details.FindRef(DetailsKey);
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Progression_Reset:
	{
		if (CatalogListing.Progression_Reset_Details.Contains(DetailsKey)) 
		{
			this->ProgressionResetDetails = CatalogListing.Progression_Reset_Details.FindRef(DetailsKey);
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Item_Template:
	{
		if (CatalogListing.Item_Template_Details.Contains(DetailsKey))
		{
			this->ItemTemplateDetails = CatalogListing.Item_Template_Details.FindRef(DetailsKey);
		}
	}
		break;
	case ELootLockerCatalogEntryEntityKind::Group: 
	{

		if (!CatalogListing.Group_Details.Contains(DetailsKey))
			break;

		auto CatalogLevelGroup = CatalogListing.Group_Details.FindRef(DetailsKey);

		FLootLockerInlinedGroupDetails InlinedGroupDetails;

		InlinedGroupDetails.Name = CatalogLevelGroup.Name;
		InlinedGroupDetails.Description = CatalogLevelGroup.Description;
		InlinedGroupDetails.Metadata = CatalogLevelGroup.Metadata;
		InlinedGroupDetails.Id = CatalogLevelGroup.Id;
		InlinedGroupDetails.Associations = CatalogLevelGroup.Associations;
		InlinedGroupDetails.Catalog_listing_id = CatalogLevelGroup.Catalog_listing_id;


		TMap<FLootLockerAssetItemDetailsKey, bool> processedOptionalAssetDetails;
		for (const auto& association : CatalogLevelGroup.Associations)
		{
			const FLootLockerItemDetailsKey& GroupDetailsKey {
				association.Catalog_listing_id,
				association.Id
			};

			switch (association.Kind)
			{
			case ELootLockerCatalogEntryEntityKind::Asset:
			{
				if (CatalogListing.Asset_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.AssetDetails.Add(CatalogListing.Asset_Details.FindRef(GroupDetailsKey));
				}
				else
				{
					// Populate variants array with all asset variants that match the basic key if there's not a single asset detail that matches. 
					// Keep track of previously added basic keys so we don't add the same optionals multiple times for multiple associations with the same basic key.
					for (const auto& OptionalDetailPair : CatalogListing.Optional_Asset_Detail_Variants)
					{
						const FLootLockerAssetItemDetailsKey& OptionalKey = OptionalDetailPair.Key;
						if (!processedOptionalAssetDetails.Contains(OptionalKey) 
							&& OptionalKey.Catalog_listing_id.Equals(GroupDetailsKey.Catalog_listing_id)
							&& OptionalKey.Item_id.Equals(GroupDetailsKey.Item_id))
						{
							InlinedGroupDetails.AssetDetails.Add(OptionalDetailPair.Value);
							processedOptionalAssetDetails.Add(OptionalKey, true);
						}
					}
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Currency:
			{
				if (CatalogListing.Currency_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.CurrencyDetails.Add(CatalogListing.Currency_Details.FindRef(GroupDetailsKey));
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Progression_Points:
			{
				if (CatalogListing.Progression_Point_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.ProgressionPointDetails.Add(CatalogListing.Progression_Point_Details.FindRef(GroupDetailsKey));
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Progression_Reset:
			{
				if (CatalogListing.Progression_Reset_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.ProgressionResetDetails.Add(CatalogListing.Progression_Reset_Details.FindRef(GroupDetailsKey));
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Item_Template:
			{
				if (CatalogListing.Item_Template_Details.Contains(GroupDetailsKey))
				{
					InlinedGroupDetails.ItemTemplateDetails.Add(CatalogListing.Item_Template_Details.FindRef(GroupDetailsKey));
				}
			}
			break;
			case ELootLockerCatalogEntryEntityKind::Group:
			default:
				break;
			}
		}

		this->GroupDetails = InlinedGroupDetails;
	}
		break;
	default:
		break;
	}

}

void FLootLockerListCatalogPricesResponse::AppendCatalogItems(FLootLockerListCatalogPricesResponse AdditionalCatalogPrices)
{
	if (!AdditionalCatalogPrices.success)
	{
		return;
	}

	Pagination.Total = AdditionalCatalogPrices.Pagination.Total;
	Pagination.Next_Cursor = AdditionalCatalogPrices.Pagination.Next_Cursor;

	for (auto& Entry : AdditionalCatalogPrices.Entries)
	{
		Entries.Add(Entry);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Asset_Details)
	{
		Asset_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Optional_Asset_Detail_Variants)
	{
		Optional_Asset_Detail_Variants.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Progression_Point_Details)
	{
		Progression_Point_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Progression_Reset_Details)
	{
		Progression_Reset_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Currency_Details)
	{
		Currency_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Group_Details) {
		Group_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Item_Template_Details)
	{
		Item_Template_Details.Add(Detail.Key, Detail.Value);
	}
}

FLootLockerListCatalogPricesResponse::FLootLockerListCatalogPricesResponse(const FInternalLootLockerListCatalogPricesResponse& ArrayResponse)
{
	success = ArrayResponse.success;
	StatusCode = ArrayResponse.StatusCode;
	FullTextFromServer = ArrayResponse.FullTextFromServer;
	ErrorData = ArrayResponse.ErrorData;
	if (!success)
	{
		return;
	}

	Catalog = ArrayResponse.Catalog;
	Entries = ArrayResponse.Entries;
	Pagination = ArrayResponse.Pagination;

	for (const auto& Detail : ArrayResponse.Assets_Details)
	{
		// Place details with variation_id or rental_option_id into separate map
		if(Detail.Variation_id.Len() > 0 || Detail.Rental_option_id.Len() > 0)
		{
			Optional_Asset_Detail_Variants.Add(FLootLockerAssetItemDetailsKey{
					Detail.Catalog_listing_id,
					Detail.Id,
					Detail.Variation_id,
					Detail.Rental_option_id
				}, Detail);
		}
		else 
		{
			Asset_Details.Add(FLootLockerItemDetailsKey{
					Detail.Catalog_listing_id,
					Detail.Id
				}, Detail);
		}
	}

	for (const auto& Detail : ArrayResponse.Progression_Points_Details)
	{
		Progression_Point_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}

	for (const auto& Detail : ArrayResponse.Progression_Resets_Details)
	{
		Progression_Reset_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}

	for (const auto& Detail : ArrayResponse.Currency_Details)
	{
		Currency_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}

	for (const auto& Detail : ArrayResponse.Group_Details) 
	{
		Group_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}

	for (const auto& Detail : ArrayResponse.Item_Template_Details)
	{
		Item_Template_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}
}

void FLootLockerListCatalogPricesV2Response::AppendCatalogItems(FLootLockerListCatalogPricesV2Response AdditionalCatalogPrices)
{
	if (!AdditionalCatalogPrices.success)
	{
		return;
	}

	Pagination.Total = AdditionalCatalogPrices.Pagination.Total;
	Pagination.Next_page = AdditionalCatalogPrices.Pagination.Next_page;
	Pagination.Current_page = AdditionalCatalogPrices.Pagination.Current_page;
	Pagination.Errors.Append(AdditionalCatalogPrices.Pagination.Errors);

	for (auto& Entry : AdditionalCatalogPrices.Entries)
	{
		Entries.Add(Entry);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Asset_Details)
	{
		Asset_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Optional_Asset_Detail_Variants)
	{
		Optional_Asset_Detail_Variants.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Progression_Point_Details)
	{
		Progression_Point_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Progression_Reset_Details)
	{
		Progression_Reset_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Currency_Details)
	{
		Currency_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Group_Details) {
		Group_Details.Add(Detail.Key, Detail.Value);
	}

	for (const auto& Detail : AdditionalCatalogPrices.Item_Template_Details)
	{
		Item_Template_Details.Add(Detail.Key, Detail.Value);
	}
}

FLootLockerListCatalogPricesV2Response::FLootLockerListCatalogPricesV2Response(const FInternalLootLockerListCatalogPricesV2Response& ArrayResponse)
{
	success = ArrayResponse.success;
	StatusCode = ArrayResponse.StatusCode;
	FullTextFromServer = ArrayResponse.FullTextFromServer;
	ErrorData = ArrayResponse.ErrorData;
	if (!success)
	{
		return;
	}

	Catalog = ArrayResponse.Catalog;
	Entries = ArrayResponse.Entries;
	Pagination = ArrayResponse.Pagination;

	for (const auto& Detail : ArrayResponse.Assets_Details)
	{
		// Place details with variation_id or rental_option_id into separate map
		if(Detail.Variation_id.Len() > 0 || Detail.Rental_option_id.Len() > 0)
		{
			Optional_Asset_Detail_Variants.Add(FLootLockerAssetItemDetailsKey{
					Detail.Catalog_listing_id,
					Detail.Id,
					Detail.Variation_id,
					Detail.Rental_option_id
				}, Detail);
		}
		else 
		{
			Asset_Details.Add(FLootLockerItemDetailsKey{
					Detail.Catalog_listing_id,
					Detail.Id
				}, Detail);
		}
	}

	for (const auto& Detail : ArrayResponse.Progression_Points_Details)
	{
		Progression_Point_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}

	for (const auto& Detail : ArrayResponse.Progression_Resets_Details)
	{
		Progression_Reset_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}

	for (const auto& Detail : ArrayResponse.Currency_Details)
	{
		Currency_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}

	for (const auto& Detail : ArrayResponse.Group_Details) 
	{
		Group_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}

	for (const auto& Detail : ArrayResponse.Item_Template_Details)
	{
		Item_Template_Details.Add(FLootLockerItemDetailsKey{
			Detail.Catalog_listing_id,
			Detail.Id
			}, Detail);
	}
}

TArray<FLootLockerInlinedCatalogEntry> FLootLockerListCatalogPricesResponse::GetLootLockerInlinedCatalogEntries() const
{
	TArray<FLootLockerInlinedCatalogEntry> InlinedEntries;
	for (const auto& CatalogEntry : Entries)
	{

		const auto& EntityKind = CatalogEntry.Entity_kind;
		InlinedEntries.Add(FLootLockerInlinedCatalogEntry(
			CatalogEntry,
			*this
		));
	}
	return InlinedEntries;
}

TArray<FLootLockerInlinedCatalogEntry> FLootLockerListCatalogPricesV2Response::GetLootLockerInlinedCatalogEntries() const
{
	TArray<FLootLockerInlinedCatalogEntry> InlinedEntries;
	for (const auto& CatalogEntry : Entries)
	{

		const auto& EntityKind = CatalogEntry.Entity_kind;
		InlinedEntries.Add(FLootLockerInlinedCatalogEntry(
			CatalogEntry,
			*this
		));
	}
	return InlinedEntries;
}

FString ULootLockerCatalogRequestHandler::ListCatalogs(const FLootLockerPlayerData& PlayerData, const FLootLockerListCatalogsResponseDelegate& OnComplete)
{
    return LLAPI<FLootLockerListCatalogsResponse>::CallAPI(FLootLockerEmptyRequest{}, ULootLockerGameEndpoints::ListCatalogs, {}, {}, PlayerData, OnComplete);
}

FString ULootLockerCatalogRequestHandler::ListCatalogItems(const FLootLockerPlayerData& PlayerData, const FString& CatalogKey, int Count, const FString& After, const FLootLockerListCatalogPricesResponseDelegate& OnComplete)
{
    TMultiMap<FString, FString> QueryParams;
    if (Count > 0) { QueryParams.Add("per_page", FString::FromInt(Count)); }
    if (!After.IsEmpty()) { QueryParams.Add("cursor", After); }

    const auto InternalResponseConverter = LLAPI<FInternalLootLockerListCatalogPricesResponse>::FResponseInspectorCallback::CreateLambda([OnComplete](const FInternalLootLockerListCatalogPricesResponse& ResponseWithArrays)
    {
	    const auto MappedResponse = FLootLockerListCatalogPricesResponse(ResponseWithArrays);
        OnComplete.ExecuteIfBound(MappedResponse);
    });

    return LLAPI<FInternalLootLockerListCatalogPricesResponse>::CallAPI(FLootLockerEmptyRequest{}, ULootLockerGameEndpoints::DeprecatedListCatalogItemsByKey, { CatalogKey }, QueryParams, PlayerData, InternalResponseConverter);
}

FString ULootLockerCatalogRequestHandler::ListCatalogItemsV2(const FLootLockerPlayerData& PlayerData, const FString& CatalogKey, int PerPage, int Page, const FLootLockerListCatalogPricesV2ResponseDelegate& OnComplete)
{
    TMultiMap<FString, FString> QueryParams;
    if (PerPage > 0) { QueryParams.Add("per_page", FString::FromInt(PerPage)); }
    if (Page > 0) { QueryParams.Add("page", FString::FromInt(Page)); }

    const auto InternalResponseConverter = LLAPI<FInternalLootLockerListCatalogPricesV2Response>::FResponseInspectorCallback::CreateLambda([OnComplete](const FInternalLootLockerListCatalogPricesV2Response& ResponseWithArrays)
    {
	    const auto MappedResponse = FLootLockerListCatalogPricesV2Response(ResponseWithArrays);
        OnComplete.ExecuteIfBound(MappedResponse);
    });

    return LLAPI<FInternalLootLockerListCatalogPricesV2Response>::CallAPI(FLootLockerEmptyRequest{}, ULootLockerGameEndpoints::ListCatalogItemsByKey, { CatalogKey }, QueryParams, PlayerData, FInternalLootLockerListCatalogPricesV2ResponseDelegate(), InternalResponseConverter);
}

FString ULootLockerCatalogRequestHandler::ListCatalogItemsById(const FLootLockerPlayerData& PlayerData, const TArray<FString>& CatalogListingIds, bool IncludeMetadata, const TArray<FString>& MetadataKeys, const FLootLockerListCatalogItemsByIdResponseDelegate& OnComplete)
{
    FLootLockerListCatalogItemsByIdRequest Request;
    Request.Ids = CatalogListingIds;

    if (IncludeMetadata)
    {
        Request.Includes.Metadata.All = (MetadataKeys.Num() == 0);
        Request.Includes.Metadata.Keys = MetadataKeys;
    }

    if (!IncludeMetadata)
    {
        return LLAPI<FLootLockerListCatalogItemsByIdResponse>::CallAPI(Request, ULootLockerGameEndpoints::ListCatalogItemsById, {}, {}, PlayerData, OnComplete);
    }

    LLAPI<FLootLockerListCatalogItemsByIdResponse>::FResponseInspectorCallback MetadataParser = LLAPI<FLootLockerListCatalogItemsByIdResponse>::FResponseInspectorCallback::CreateLambda([OnComplete](FLootLockerListCatalogItemsByIdResponse& Response)
    {
        if (!Response.success || Response.Items.Num() == 0)
        {
            OnComplete.ExecuteIfBound(Response);
            return;
        }
        TSharedPtr<FJsonObject> FullJsonObject = LootLockerUtilities::JsonObjectFromFString(Response.FullTextFromServer);
        if (!FullJsonObject.IsValid())
        {
            OnComplete.ExecuteIfBound(Response);
            return;
        }
        TArray<TSharedPtr<FJsonValue>> JsonItems = FullJsonObject.Get()->GetArrayField(TEXT("items"));
        if (JsonItems.Num() != Response.Items.Num())
        {
            OnComplete.ExecuteIfBound(Response);
            return;
        }

        for (int i = 0; i < JsonItems.Num(); i++)
        {
            TSharedPtr<FJsonObject> JsonItemObject = JsonItems[i].Get()->AsObject();
            // Parse entry-level metadata
            TArray<TSharedPtr<FJsonValue>> JsonMetadataArray = JsonItemObject.Get()->GetArrayField(TEXT("metadata"));
            FLootLockerListCatalogItemsByIdEntry& Entry = Response.Items[i];

            for (int j = 0; j < JsonMetadataArray.Num(); j++)
            {
                TSharedPtr<FJsonObject> JsonMetadataObject = JsonMetadataArray[j].Get()->AsObject();
                FString MetadataKey = JsonMetadataObject.Get()->GetStringField(TEXT("key"));
                for (int k = 0; k < Entry.Metadata.Num(); k++)
                {
                    if (Entry.Metadata[k].Key.Equals(MetadataKey))
                    {
                        Entry.Metadata[k]._INTERNAL_SetJsonRepresentation(*JsonMetadataObject.Get());
                        break;
                    }
                }
            }
        }

        OnComplete.ExecuteIfBound(Response);
    });

    return LLAPI<FLootLockerListCatalogItemsByIdResponse>::CallAPI(Request, ULootLockerGameEndpoints::ListCatalogItemsById, {}, {}, PlayerData, FLootLockerListCatalogItemsByIdResponseDelegate(), MetadataParser);
}
