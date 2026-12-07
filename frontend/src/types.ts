export type PriceLevel = [number, number];

export interface OrderBook {
    bids: PriceLevel[];
    asks: PriceLevel[];
}

export interface Trade {
    id: number;
    buyOrderId: number;
    sellOrderId: number;
    price: number;
    quantity: number;
}

export interface OrderRequest {
    isBuy: boolean;
    price: number;
    quantity: number;
}

export interface OrderResponse {
    accepted: boolean;
    orderId: number;
}

export interface CancelResponse {
    cancelled: boolean;
    orderId: number;
}

export interface Order {
    id: number;
    isBuy: boolean;
    price: number;
    quantity: number;
}