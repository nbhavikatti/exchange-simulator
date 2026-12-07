import { useState, useEffect } from 'react';
import type { FormEvent } from 'react';
import type { OrderBook, Trade } from './types';
import {
  getOrderBook,
  getTrades,
  placeOrder,
  cancelOrder
} from './api';
import './App.css';

function App() {
  const [book, setBook] = useState<OrderBook>({
    bids: [],
    asks: []
  });
  const [trades, setTrades] = useState<Trade[]>([]);
  const [isBuy, setIsBuy] = useState(true);
  const [price, setPrice] = useState('');
  const [quantity, setQuantity] = useState('');
  const [cancelId, setCancelId] = useState('');
  const [message, setMessage] = useState('');
  const [connected, setConnected] = useState(false);

  // retrieve the latest market data
  async function refreshMarket() {
    try {
      const [newBook, newTrades] = await Promise.all([
        getOrderBook(),
        getTrades()
      ]);

      setBook(newBook);
      setTrades(newTrades);
      setConnected(true);
    } catch {
      setConnected(false);
    }
  }

  // refresh market data every second
  useEffect(() => {
    void refreshMarket();

    const interval = setInterval(refreshMarket, 1000);

    return () => clearInterval(interval);
  }, []);

  // submit a new limit order
  async function handleSubmit(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();

    const priceInCents = Math.round(Number(price) * 100);
    const orderQuantity = Number(quantity);

    if (
      !Number.isInteger(priceInCents) ||
      priceInCents <= 0 ||
      !Number.isInteger(orderQuantity) ||
      orderQuantity <= 0
    ) {
      setMessage('Invalid price or quantity.');
      return;
    }

    try {
      const response = await placeOrder({
        isBuy,
        price: priceInCents,
        quantity: orderQuantity
      });

      setMessage(`Order #${response.orderId} accepted.`);
      await refreshMarket();
    } catch (error) {
      setMessage((error as Error).message);
    }
  }

  // cancel an existing order
  async function handleCancel(event: FormEvent<HTMLFormElement>) {
    event.preventDefault();

    try {
      const response = await cancelOrder(Number(cancelId));

      setMessage(`Order #${response.orderId} cancelled.`);
      await refreshMarket();
    } catch (error) {
      setMessage((error as Error).message);
    }
  }

  // convert integer cents to a formatted dollar price
  function formatPrice(price: number) {
    return `$${(price / 100).toFixed(2)}`;
  }

  const bestBid = book.bids[0]?.[0];
  const bestAsk = book.asks[0]?.[0];

  const spread =
    bestBid !== undefined && bestAsk !== undefined
      ? bestAsk - bestBid
      : undefined;

  return (
    <main className="dashboard">
      <header>
        <h1>Exchange Simulator</h1>
        <span className={connected ? 'buy' : 'sell'}>
          {connected ? '● Connected' : '● Disconnected'}
        </span>
      </header>

      <section className="market-stats">
        <div>
          <h3>Best Bid</h3>
          <p className="buy">
            {bestBid !== undefined
              ? formatPrice(bestBid)
              : '—'}
          </p>
        </div>

        <div>
          <h3>Best Ask</h3>
          <p className="sell">
            {bestAsk !== undefined
              ? formatPrice(bestAsk)
              : '—'}
          </p>
        </div>

        <div>
          <h3>Spread</h3>
          <p>
            {spread !== undefined
              ? formatPrice(spread)
              : '—'}
          </p>
        </div>
      </section>

      <div className="market-grid">
        <section className="panel">
          <h2>Order Book</h2>

          <table>
            <thead>
              <tr>
                <th>Price</th>
                <th>Quantity</th>
              </tr>
            </thead>
            <tbody>
              {[...book.asks].reverse().map(([p, q]) => (
                <tr key={p} className="sell">
                  <td>{formatPrice(p)}</td>
                  <td>{q}</td>
                </tr>
              ))}

              <tr className="book-divider">
                <td colSpan={2}>Spread</td>
              </tr>

              {book.bids.map(([p, q]) => (
                <tr key={p} className="buy">
                  <td>{formatPrice(p)}</td>
                  <td>{q}</td>
                </tr>
              ))}
            </tbody>
          </table>
        </section>

        <section className="panel">
          <h2>Place Order</h2>

          <div className="side-selector">
            <button
              className={isBuy ? 'active-buy' : ''}
              onClick={() => setIsBuy(true)}
            >
              Buy
            </button>

            <button
              className={!isBuy ? 'active-sell' : ''}
              onClick={() => setIsBuy(false)}
            >
              Sell
            </button>
          </div>

          <form onSubmit={handleSubmit}>
            <label>Limit Price ($)</label>
            <input
              type="number"
              min="0.01"
              step="0.01"
              value={price}
              onChange={e => setPrice(e.target.value)}
              required
            />

            <label>Quantity</label>
            <input
              type="number"
              min="1"
              step="1"
              value={quantity}
              onChange={e => setQuantity(e.target.value)}
              required
            />

            <button
              className={isBuy ? 'active-buy' : 'active-sell'}
              type="submit"
            >
              {isBuy ? 'Buy' : 'Sell'}
            </button>
          </form>

          <h2>Cancel Order</h2>

          <form onSubmit={handleCancel}>
            <input
              type="number"
              min="1"
              step="1"
              placeholder="Order ID"
              value={cancelId}
              onChange={e => setCancelId(e.target.value)}
              required
            />

            <button type="submit">Cancel Order</button>
          </form>

          <p className="message">{message}</p>
        </section>
      </div>

      <section className="panel">
        <h2>Trade History</h2>

        <table>
          <thead>
            <tr>
              <th>Trade ID</th>
              <th>Buy Order</th>
              <th>Sell Order</th>
              <th>Price</th>
              <th>Quantity</th>
            </tr>
          </thead>

          <tbody>
            {[...trades].reverse().map(trade => (
              <tr key={trade.id}>
                <td>{trade.id}</td>
                <td>{trade.buyOrderId}</td>
                <td>{trade.sellOrderId}</td>
                <td>{formatPrice(trade.price)}</td>
                <td>{trade.quantity}</td>
              </tr>
            ))}
          </tbody>
        </table>

        {trades.length === 0 && <p>No trades yet.</p>}
      </section>
    </main>
  );
}

export default App;