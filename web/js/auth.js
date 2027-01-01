const signupForm=document.getElementById("signupForm");
const loginForm=document.getElementById("loginForm");
function showLogin()
{
    signupForm.classList.add("hidden");
    loginForm.classList.remove("hidden");
}
function showSignup()
{
    loginForm.classList.add("hidden");
    signupForm.classList.remove("hidden");
}
document.getElementById("toLogin").addEventListener("click",showLogin);
document.getElementById("toSignup").addEventListener("click",showSignup);
if(location.hash=="#login")
{
    showLogin();
}
const showButtons=document.querySelectorAll(".show");
for(let i=0;i<showButtons.length;i++)
{
    showButtons[i].addEventListener("click",function()
    {
        const a=showButtons[i].parentElement.querySelector("input");
        if(a.type=="password")
        {
            a.type="text";
            showButtons[i].textContent="Hide";
        }
        else
        {
            a.type="password";
            showButtons[i].textContent="Show";
        }
    });
}
signupForm.addEventListener("submit",function(e)
{
    e.preventDefault();
});
loginForm.addEventListener("submit",function(e)
{
    e.preventDefault();
});
