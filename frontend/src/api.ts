import type {
    OrderBook,
    Trade,
    OrderRequest,
    OrderResponse,
    CancelResponse,
    Order
} from './types';

const BASE_URL = '/api';

// helper function for making HTTP requests
async function request<T>(
    endpoint: string,
    options?: RequestInit
): Promise<T> {
    const response = await fetch(`${BASE_URL}${endpoint}`, options);

    if (!response.ok) {
        const body = await response.json().catch(() => null);
        throw new Error(body?.error || `HTTP error: ${response.status}`);
    }

    return response.json();
}

// retrieve the current order book
export async function getOrderBook(): Promise<OrderBook> {
    return request<OrderBook>('/orderbook');
}

// retrieve all executed trades
export async function getTrades(): Promise<Trade[]> {
    return request<Trade[]>('/trades');
}

// submit a new limit order
export async function placeOrder(
    order: OrderRequest
): Promise<OrderResponse> {
    return request<OrderResponse>('/orders', {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify(order)
    });
}

// cancel an existing order
export async function cancelOrder(
    orderId: number
): Promise<CancelResponse> {
    return request<CancelResponse>(`/orders/${orderId}`, {
        method: 'DELETE'
    });
}

// retrieve all currently resting orders
export async function getActiveOrders(): Promise<Order[]> {
    return request<Order[]>('/orders');
}