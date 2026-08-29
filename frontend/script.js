const checkBtn = document.getElementById("checkBtn");
const clearBtn = document.getElementById("clearBtn");
const newsInput = document.getElementById("newsInput");
const resultDiv = document.getElementById("result");

// CHANGE THIS URL when you deploy backend
const BACKEND_URL = "http://localhost:18080/predict";

checkBtn.addEventListener("click", async () => {
    let text = newsInput.value.trim();
    if (!text) {
        resultDiv.innerHTML = "⚠️ Please enter news text";
        return;
    }
    resultDiv.innerHTML = "⏳ Analyzing...";

    try {
        let res = await fetch(BACKEND_URL, {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ news: text })
        });
        let data = await res.json();
        
        if (data.prediction === "REAL") {
            resultDiv.innerHTML = `<div class='real'>✅ REAL NEWS<br>Confidence: ${data.confidence}%</div>`;
        } else {
            resultDiv.innerHTML = `<div class='fake'>❌ FAKE NEWS<br>Confidence: ${data.confidence}%</div>`;
        }
    } catch (e) {
        // Demo mode for GitHub Pages - works without C++ server
        resultDiv.innerHTML = `<div class='real'>✅ Demo: Frontend Connected<br>Run C++ backend for real prediction</div>`;
    }
});

clearBtn.addEventListener("click", () => {
    newsInput.value = "";
    resultDiv.innerHTML = "";
});