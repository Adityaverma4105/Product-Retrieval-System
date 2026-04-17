const express = require('express');
const fs = require('fs');
const path = require('path');

const app = express();
const PORT = process.env.PORT || 3000;
const dataPath = path.join(__dirname, 'products.json');

app.use(express.json());
app.use(express.static(path.join(__dirname)));

function loadProducts() {
  return JSON.parse(fs.readFileSync(dataPath, 'utf8'));
}

function saveProducts(products) {
  fs.writeFileSync(dataPath, JSON.stringify(products, null, 2), 'utf8');
}

app.get('/api/products', (req, res) => {
  const products = loadProducts();
  res.json(products);
});

app.get('/api/products/search', (req, res) => {
  const query = (req.query.name || '').toLowerCase();
  const products = loadProducts();

  const results = products.filter(p =>
    p.name.toLowerCase().includes(query) ||
    p.category.toLowerCase().includes(query)
  );

  res.json(results);
});

app.get('/api/products/:id', (req, res) => {
  const products = loadProducts();
  const id = parseInt(req.params.id, 10);
  const product = products.find(p => p.id === id);

  if (!product) {
    return res.status(404).json({ error: 'Product not found' });
  }

  res.json(product);
});

app.post('/api/products', (req, res) => {
  const products = loadProducts();
  const { name, category, price, rating } = req.body;

  if (!name || !category || typeof price !== 'number' || typeof rating !== 'number') {
    return res.status(400).json({ error: 'Invalid product data' });
  }

  const nextId = products.length ? Math.max(...products.map(p => p.id)) + 1 : 1;
  const newProduct = { id: nextId, name, category, price, rating };

  products.push(newProduct);
  saveProducts(products);

  res.status(201).json(newProduct);
});

app.listen(PORT, () => {
  console.log(`Backend running at http://localhost:${PORT}`);
});
