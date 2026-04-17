// Load and display all products on page load
window.addEventListener('DOMContentLoaded', function() {
    displayAllProducts();
});

// Section Navigation
function showSection(sectionId) {
    const sections = document.querySelectorAll('.section');
    sections.forEach(section => section.classList.remove('active'));
    
    const activeSection = document.getElementById(sectionId);
    if (activeSection) {
        activeSection.classList.add('active');
    }

    if (sectionId === 'product') {
        displayAllProducts();
    }
}

// Display all products
function displayAllProducts() {
    fetch('/api/products')
        .then(response => response.json())
        .then(products => {
            const productsList = document.getElementById('products-list');
            productsList.innerHTML = '';

            products.forEach(p => {
                const productItem = document.createElement('div');
                productItem.className = 'product-item';
                productItem.innerHTML = `
                    <h4>${p.name}</h4>
                    <p><strong>Category:</strong> ${p.category}</p>
                    <p><strong>Price:</strong> ₹${p.price.toFixed(2)}</p>
                    <p><strong>Rating:</strong> ${p.rating} ⭐</p>
                `;
                productsList.appendChild(productItem);
            });
        })
        .catch(error => {
            console.error('Failed to load products:', error);
            document.getElementById('products-list').innerHTML = 'Unable to load products. Make sure the backend server is running.';
        });
}

// Search Product
function searchProduct() {
    const query = document.getElementById("search").value.trim();
    const resultsContainer = document.getElementById("results");

    if (!query) {
        resultsContainer.innerHTML = "Please enter a product name to search.";
        return;
    }

    fetch(`/api/products/search?name=${encodeURIComponent(query)}`)
        .then(response => response.json())
        .then(products => {
            if (!products.length) {
                resultsContainer.innerHTML = "No product found";
                return;
            }

            const resultHTML = products.map(p => `
                <div class="product-card">
                    <h3>${p.name}</h3>
                    <p>Category: ${p.category}</p>
                    <p>Price: ₹${p.price.toFixed(2)}</p>
                    <p>Rating: ${p.rating} ⭐</p>
                </div>
            `).join("");

            resultsContainer.innerHTML = resultHTML;
        })
        .catch(error => {
            console.error('Search failed:', error);
            resultsContainer.innerHTML = "Unable to reach backend. Start the server and refresh.";
        });
}

// Send Contact Message
function sendMessage() {
    const name = document.getElementById('contact-name').value.trim();
    const email = document.getElementById('contact-email').value.trim();
    const message = document.getElementById('contact-message').value.trim();
    const statusDiv = document.getElementById('message-status');

    if (!name || !email || !message) {
        statusDiv.className = 'error';
        statusDiv.textContent = 'Please fill in all fields.';
        return;
    }

    // Simulate sending message (in a real app, this would send to a backend)
    statusDiv.className = 'success';
    statusDiv.textContent = `✅ Thank you, ${name}! Your message has been sent. We'll contact you at ${email} soon.`;

    // Clear form
    document.getElementById('contact-name').value = '';
    document.getElementById('contact-email').value = '';
    document.getElementById('contact-message').value = '';

    // Clear status after 5 seconds
    setTimeout(() => {
        statusDiv.textContent = '';
    }, 5000);
}

// Allow Enter key to search
document.addEventListener('DOMContentLoaded', function() {
    const searchInput = document.getElementById('search');
    if (searchInput) {
        searchInput.addEventListener('keypress', function(e) {
            if (e.key === 'Enter') {
                searchProduct();
            }
        });
    }
});
